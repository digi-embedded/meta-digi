/*
 * Copyright (C) 2026, Digi International Inc.
 *
 * SPDX-License-Identifier: MIT
 */

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <linux/mmc/ioctl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <unistd.h>

#define MMC_RSP_PRESENT (1 << 0)
#define MMC_RSP_CRC (1 << 2)
#define MMC_RSP_OPCODE (1 << 4)
#define MMC_CMD_ADTC (1 << 5)
#define MMC_RSP_R1 (MMC_RSP_PRESENT | MMC_RSP_CRC | MMC_RSP_OPCODE)

#define MMC_SEND_EXT_CSD 8
#define EXT_CSD_SIZE 512
#define EXT_CSD_PRE_EOL_INFO 267
#define EXT_CSD_DEVICE_LIFE_TIME_EST_TYP_A 268
#define EXT_CSD_DEVICE_LIFE_TIME_EST_TYP_B 269
#define SECTOR_SIZE 512ULL

struct identity_info {
	char manfid[32];
	char name[64];
	char oemid[32];
	char fwrev[64];
	char cid[128];
	char capacity[64];
};

static int is_block_device(const char *path)
{
	struct stat st;

	return stat(path, &st) == 0 && S_ISBLK(st.st_mode);
}

static const char *basename_ptr(const char *path)
{
	const char *slash = strrchr(path, '/');

	return slash ? slash + 1 : path;
}

static int read_sysfs_file(const char *path, char *buffer, size_t size)
{
	FILE *file;

	if (size == 0)
		return -1;

	file = fopen(path, "r");
	if (!file)
		return -1;

	if (!fgets(buffer, size, file)) {
		fclose(file);
		return -1;
	}
	fclose(file);

	buffer[strcspn(buffer, "\r\n")] = '\0';

	return 0;
}

static int is_emmc_device(const char *device)
{
	char path[PATH_MAX + 32];
	char type[16];

	sprintf(path, "/sys/class/block/%s/device/type", basename_ptr(device));

	return is_block_device(device) &&
		read_sysfs_file(path, type, sizeof(type)) == 0 &&
		strcmp(type, "MMC") == 0;
}

static int read_ext_csd(const char *device, uint8_t ext_csd[EXT_CSD_SIZE])
{
	struct mmc_ioc_cmd cmd;
	int fd;
	int ret;

	fd = open(device, O_RDONLY);
	if (fd < 0)
		return -1;

	memset(&cmd, 0, sizeof(cmd));
	memset(ext_csd, 0, EXT_CSD_SIZE);

	cmd.opcode = MMC_SEND_EXT_CSD;
	cmd.arg = 0;
	cmd.write_flag = 0;
	cmd.flags = MMC_RSP_R1 | MMC_CMD_ADTC;
	cmd.blksz = EXT_CSD_SIZE;
	cmd.blocks = 1;
	cmd.cmd_timeout_ms = 5000;
	mmc_ioc_cmd_set_data(cmd, ext_csd);

	ret = ioctl(fd, MMC_IOC_CMD, &cmd);
	if (ret < 0) {
		int saved_errno = errno;

		close(fd);
		errno = saved_errno;
		return ret;
	}

	close(fd);
	return 0;
}

static const char *decode_pre_eol(uint8_t value)
{
	switch (value) {
	case 0x00:
		return "not defined";
	case 0x01:
		return "normal";
	case 0x02:
		return "warning, 80% reserved blocks consumed";
	case 0x03:
		return "urgent, 90% reserved blocks consumed";
	default:
		return "unknown";
	}
}

static const char *decode_life_time(uint8_t value)
{
	switch (value) {
	case 0x00:
		return "not defined";
	case 0x01:
		return "0-10% used";
	case 0x02:
		return "10-20% used";
	case 0x03:
		return "20-30% used";
	case 0x04:
		return "30-40% used";
	case 0x05:
		return "40-50% used";
	case 0x06:
		return "50-60% used";
	case 0x07:
		return "60-70% used";
	case 0x08:
		return "70-80% used";
	case 0x09:
		return "80-90% used";
	case 0x0a:
		return "90-100% used";
	case 0x0b:
		return "exceeded estimated lifetime";
	default:
		return "unknown";
	}
}

static void print_row(const char *metric, const char *value, const char *notes)
{
	printf("%-34s  %-22s  %s\n", metric, value && value[0] ? value : "n/a",
	       notes ? notes : "");
}

static void print_table_header(const char *title)
{
	printf("%s\n", title);
	printf("%-34s  %-22s  %s\n", "Metric", "Value", "Notes");
	printf("%-34s  %-22s  %s\n", "------", "-----", "-----");
}

static void print_hex_row(const char *metric, uint8_t value, const char *notes)
{
	char value_text[8];

	sprintf(value_text, "0x%02x", value);
	print_row(metric, value_text, notes);
}

static int parse_u64(const char *text, uint64_t *value)
{
	char *endptr;
	unsigned long long parsed;

	errno = 0;
	parsed = strtoull(text, &endptr, 10);
	if (errno != 0 || endptr == text || *endptr != '\0')
		return -1;

	*value = parsed;
	return 0;
}

static void print_life_estimate_rows(const uint8_t ext_csd[EXT_CSD_SIZE])
{
	int has_extended_health = 0;

	if (ext_csd[EXT_CSD_PRE_EOL_INFO] != 0x00) {
		print_hex_row("PRE_EOL_INFO", ext_csd[EXT_CSD_PRE_EOL_INFO],
			      decode_pre_eol(ext_csd[EXT_CSD_PRE_EOL_INFO]));
		has_extended_health = 1;
	}

	if (ext_csd[EXT_CSD_DEVICE_LIFE_TIME_EST_TYP_A] != 0x00) {
		char notes[64];

		snprintf(notes, sizeof(notes), "%s (SLC area)",
			 decode_life_time(ext_csd[EXT_CSD_DEVICE_LIFE_TIME_EST_TYP_A]));
		print_hex_row("DEVICE_LIFE_TIME_EST_TYP_A",
			      ext_csd[EXT_CSD_DEVICE_LIFE_TIME_EST_TYP_A],
			      notes);
		has_extended_health = 1;
	}

	if (ext_csd[EXT_CSD_DEVICE_LIFE_TIME_EST_TYP_B] != 0x00) {
		char notes[64];

		snprintf(notes, sizeof(notes), "%s (MLC/TLC area)",
			 decode_life_time(ext_csd[EXT_CSD_DEVICE_LIFE_TIME_EST_TYP_B]));
		print_hex_row("DEVICE_LIFE_TIME_EST_TYP_B",
			      ext_csd[EXT_CSD_DEVICE_LIFE_TIME_EST_TYP_B],
			      notes);
		has_extended_health = 1;
	}

	if (!has_extended_health) {
		print_row("Warning", "unavailable",
			  "eMMC does not report extended lifetime/pre-EOL fields");
	}
}

static void format_device_size(const char *device, char *size_text)
{
	char path[PATH_MAX + 32];
	char sectors_text[32];
	uint64_t sectors;
	uint64_t bytes;

	sprintf(path, "/sys/class/block/%s/size", basename_ptr(device));
	if (read_sysfs_file(path, sectors_text, sizeof(sectors_text)) < 0 ||
	    parse_u64(sectors_text, &sectors) < 0)
		return;

	bytes = sectors * SECTOR_SIZE;
	sprintf(size_text, "%.1f GiB (%llu bytes)",
		(double)bytes / (1024.0 * 1024.0 * 1024.0),
		(unsigned long long)bytes);
}

static void read_identity_attrs(const char *device, struct identity_info *identity)
{
	char path[PATH_MAX + 32];

	sprintf(path, "/sys/class/block/%s/device/manfid", basename_ptr(device));
	read_sysfs_file(path, identity->manfid, sizeof(identity->manfid));

	sprintf(path, "/sys/class/block/%s/device/name", basename_ptr(device));
	read_sysfs_file(path, identity->name, sizeof(identity->name));

	sprintf(path, "/sys/class/block/%s/device/oemid", basename_ptr(device));
	read_sysfs_file(path, identity->oemid, sizeof(identity->oemid));

	sprintf(path, "/sys/class/block/%s/device/fwrev", basename_ptr(device));
	read_sysfs_file(path, identity->fwrev, sizeof(identity->fwrev));

	sprintf(path, "/sys/class/block/%s/device/cid", basename_ptr(device));
	read_sysfs_file(path, identity->cid, sizeof(identity->cid));

	format_device_size(device, identity->capacity);
}

static void print_device_report(const char *device, const struct identity_info *identity,
				const uint8_t ext_csd[EXT_CSD_SIZE])
{
	printf("\neMMC device [%s]\n", device);
	print_table_header("eMMC Information");
	print_row("Manufacturer ID", identity->manfid, "CID MID from eMMC");
	print_row("Product name", identity->name, "CID product name");
	print_life_estimate_rows(ext_csd);
	print_row("Capacity", identity->capacity, "User area size from sysfs");
	print_row("OEM ID", identity->oemid, "");
	print_row("Firmware revision", identity->fwrev, "");
	print_row("CID", identity->cid, "");
	printf("\n");
}

static int report_device(const char *device)
{
	uint8_t ext_csd[EXT_CSD_SIZE];
	struct identity_info identity = {
		.manfid = "unknown",
		.name = "unknown",
		.oemid = "unknown",
		.fwrev = "unknown",
		.cid = "unknown",
		.capacity = "unknown",
	};

	read_identity_attrs(device, &identity);

	if (read_ext_csd(device, ext_csd) < 0) {
		fprintf(stderr, "Error: failed to read EXT_CSD from %s: %s\n",
			device, strerror(errno));
		return 1;
	}

	print_device_report(device, &identity, ext_csd);
	return 0;
}

int main(int argc, char *argv[])
{
	if (argc != 1) {
		fprintf(stderr, "Error: emmc-info does not accept arguments\n");
		fprintf(stderr, "Usage: %s\n", argv[0]);
		return 1;
	}

	int found = 0;

	for (int i = 0; i < 10; i++) {
		char base[32];

		sprintf(base, "/dev/mmcblk%d", i);
		if (!is_emmc_device(base))
			continue;

		if (report_device(base) != 0)
			return 1;

		found++;
	}

	if (found > 0)
		return 0;

	fprintf(stderr, "Error: unable to autodetect an eMMC block device\n");
	return 1;
}
