#!/usr/bin/env python3
# -*- coding: utf-8 -*-

#
# Register a single visible face under the name requested by the browser.
# Save its embedding without overwriting existing records and report the result.
#

import json
import os
import re
import time
import numpy as np


class FaceEnrollment:
    def __init__(self, directory):
        self.directory = directory

    def poll(self, pipe):
        path = os.path.join(self.directory, 'enroll-request.json')
        try:
            with open(path) as request:
                data = json.load(request)
            os.unlink(path)
        except FileNotFoundError:
            return
        result = {'id': data.get('id')}
        try:
            name = data.get('name', '')
            if not re.fullmatch(r'[A-Za-z0-9_-]{1,32}', name):
                raise ValueError('Use 1-32 letters, digits, underscores or hyphens.')
            detections, embedding, captured = pipe.ui.browser_snapshot
            if not detections or len(detections) != 1 or embedding is None:
                raise ValueError('Exactly one face must be visible to register a name.')
            if time.monotonic() - captured > 2:
                raise ValueError('No recent face result. Face the camera and try again.')
            if not pipe.facenet.db_check_embedding_format(embedding):
                raise ValueError('Invalid face embedding. Please try again.')
            destination = os.path.join(pipe.facenet.database_dir, name + '.npy')
            temporary = os.path.join(pipe.facenet.database_dir,
                                     '.enroll-' + os.urandom(8).hex() + '.tmp')
            try:
                with open(temporary, 'xb') as record:
                    os.chmod(temporary, 0o600)
                    np.save(record, embedding)
                # Publish a complete record without overwriting existing names.
                os.link(temporary, destination)
            finally:
                if os.path.exists(temporary):
                    os.unlink(temporary)
            database = pipe.mface_db.copy()
            pipe.facenet.db_add_record(database, name, embedding)
            pipe.mface_db = database
            result.update(ok=True, message='Registered ' + name + '.')
        except FileExistsError:
            result.update(ok=False, message='That name already exists. Choose another name.')
        except (ValueError, OSError) as error:
            result.update(ok=False, message=str(error))
        output = os.path.join(self.directory, 'enroll-result.json')
        with open(output + '.tmp', 'w') as response:
            json.dump(result, response)
        os.replace(output + '.tmp', output)
