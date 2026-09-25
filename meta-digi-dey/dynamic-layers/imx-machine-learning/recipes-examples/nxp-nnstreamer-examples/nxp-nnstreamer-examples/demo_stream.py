#!/usr/bin/env python3
# -*- coding: utf-8 -*-

#
# Run the NXP demo pipelines and publish annotated JPEG frames for the
# browser viewer, preserving the alignment between video and detections.
#

import os
import re
import signal
import sys
import gi
gi.require_version('Gst', '1.0')
from gi.repository import Gst, GLib

SINK = ('queue max-size-buffers=1 leaky=downstream ! videoconvert ! '
        'videoscale add-borders=true ! '
        'video/x-raw,width=960,height=540,pixel-aspect-ratio=1/1 ! '
        'jpegenc quality=80 ! appsink name=browser sync=false '
        'max-buffers=1 drop=true emit-signals=true')


class BrowserOutput:
    def __init__(self, pipeline):
        self.path = os.environ['NPU_DEMO_FRAME']
        self.sink = pipeline.get_by_name('browser')
        self.handler = self.sink.connect('new-sample', self.sample)

    def sample(self, sink):
        sample = sink.emit('pull-sample')
        if sample is None:
            return Gst.FlowReturn.EOS
        buffer = sample.get_buffer()
        try:
            # Readers always see one complete JPEG. /run is RAM-backed.
            with open(self.path + '.tmp', 'wb') as frame:
                frame.write(buffer.extract_dup(0, buffer.get_size()))
            os.replace(self.path + '.tmp', self.path)
        except OSError as error:
            print(f'Browser frame output failed: {error}', file=sys.stderr)
            return Gst.FlowReturn.ERROR
        return Gst.FlowReturn.OK


def browser_pipeline(args):
    args = list(args)
    # Keep the sensor's supported capture mode, but avoid allocating 1080p
    # overlay/compositor buffers alongside Chromium's GPU surfaces.
    tee = args.index('tee')
    capture = next(arg for arg in args[:tee]
                   if arg.startswith('video/x-raw,') and 'width=' in arg)
    width = int(re.search(r'(?:^|,)width=(\d+)', capture).group(1))
    height = int(re.search(r'(?:^|,)height=(\d+)', capture).group(1))
    scale = min(1.0, 960 / width, 540 / height)
    width, height = int(width * scale) // 2 * 2, int(height * scale) // 2 * 2
    # Both mixer inputs must use the same pixel geometry. Otherwise a 4:3
    # camera stretched to 16:9 negotiates PAR=3/4, while tensor_decoder emits
    # square pixels; the compositor then scales video and boxes differently.
    args[tee:tee] = ['imxvideoconvert_g2d', '!',
                     f'video/x-raw,width={width},height={height},'
                     'format=YUY2,pixel-aspect-ratio=1/1', '!']
    args = [f'option4={width}:{height}' if arg.startswith('option4=') else arg
            for arg in args]
    index = args.index('waylandsink')
    return args[:index] + SINK.split()


def main():
    Gst.init(None)
    pipeline = Gst.parse_launchv(browser_pipeline(sys.argv[1:]))
    output = BrowserOutput(pipeline)
    loop = GLib.MainLoop()
    result = 0

    def stop(*unused):
        loop.quit()
        return False

    def message(bus, msg):
        nonlocal result
        if msg.type == Gst.MessageType.ERROR:
            error, debug = msg.parse_error()
            print(f'{error}: {debug}', file=sys.stderr, flush=True)
            result = 1
            stop()
        elif msg.type == Gst.MessageType.EOS:
            stop()

    bus = pipeline.get_bus()
    bus.add_signal_watch()
    bus.connect('message', message)
    for sig in (signal.SIGINT, signal.SIGTERM):
        GLib.unix_signal_add(GLib.PRIORITY_DEFAULT, sig, stop)
    try:
        if pipeline.set_state(Gst.State.PLAYING) == Gst.StateChangeReturn.FAILURE:
            return 1
        loop.run()
    finally:
        pipeline.set_state(Gst.State.NULL)
        bus.remove_signal_watch()
    return result


if __name__ == '__main__':
    sys.exit(main())
