/*
 * Copyright (C) 2026, Digi International Inc.
 *
 * SPDX-License-Identifier: MIT
 */

#include <errno.h>
#include <ctype.h>
#include <dirent.h>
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
#define EXT_CSD_ENH_START_ADDR 136
#define EXT_CSD_ENH_SIZE_MULT 140
#define EXT_CSD_PARTITION_SETTING_COMPLETED 155
#define EXT_CSD_PARTITION_ATTRIBUTE 156
#define EXT_CSD_MAX_ENH_SIZE_MULT 157
#define EXT_CSD_PARTITIONING_SUPPORT 160
#define EXT_CSD_HC_WP_GRP_SIZE 221
#define EXT_CSD_HC_ERASE_GRP_SIZE 224
#define EXT_CSD_PRE_EOL_INFO 267
#define EXT_CSD_DEVICE_LIFE_TIME_EST_TYP_A 268
#define EXT_CSD_DEVICE_LIFE_TIME_EST_TYP_B 269
#define EXT_CSD_PARTITIONING_SUPPORT_ENH_ATTRIBUTE (1 << 1)
#define EXT_CSD_PARTITION_ATTRIBUTE_ENH_USR (1 << 0)
#define MAX_PARTITIONS 128
#define SYSFS_NAME_SIZE 256
#define PARTITION_TEXT_SIZE (SYSFS_NAME_SIZE * 2 + 4)
#define SECTOR_SIZE 512ULL
#define KIB_SIZE 1024ULL
#define HC_ERASE_UNIT_SIZE (512ULL * KIB_SIZE)

struct partition_info {
	char name[SYSFS_NAME_SIZE];
	char partname[SYSFS_NAME_SIZE];
	uint64_t start;
	uint64_t size;
};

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

static uint32_t read_le24(const uint8_t *data)
{
	return (uint32_t)data[0] | ((uint32_t)data[1] << 8) | ((uint32_t)data[2] << 16);
}

static uint32_t read_le32(const uint8_t *data)
{
	return (uint32_t)data[0] | ((uint32_t)data[1] << 8) |
	       ((uint32_t)data[2] << 16) | ((uint32_t)data[3] << 24);
}

static void format_size(char *buffer, uint64_t bytes)
{
	const char *unit = "B";
	double scaled = (double)bytes;

	if (bytes >= (1ULL << 30)) {
		scaled = (double)bytes / (double)(1ULL << 30);
		unit = "GiB";
	} else if (bytes >= (1ULL << 20)) {
		scaled = (double)bytes / (double)(1ULL << 20);
		unit = "MiB";
	} else if (bytes >= (1ULL << 10)) {
		scaled = (double)bytes / (double)(1ULL << 10);
		unit = "KiB";
	}

	sprintf(buffer, "%.2f %s", scaled, unit);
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

static void format_sector_range(char *buffer, uint64_t start, uint64_t count)
{
	uint64_t end = count > 0 ? start + count - 1 : start;

	sprintf(buffer, "%llu-%llu", (unsigned long long)start,
		(unsigned long long)end);
}

static int is_partition_of_device(const char *device_name, const char *partition_name)
{
	size_t device_len = strlen(device_name);
	const char *suffix;

	if (strncmp(partition_name, device_name, device_len) != 0)
		return 0;

	suffix = partition_name + device_len;
	if (*suffix++ != 'p' || *suffix == '\0')
		return 0;

	while (*suffix) {
		if (!isdigit((unsigned char)*suffix))
			return 0;
		suffix++;
	}

	return 1;
}

static void read_partition_partname(const char *partition_name, char *partname)
{
	char path[PATH_MAX + 32];
	char line[256];
	FILE *file;

	partname[0] = '\0';

	sprintf(path, "/sys/class/block/%s/uevent", partition_name);

	file = fopen(path, "r");
	if (!file)
		return;

	while (fgets(line, sizeof(line), file)) {
		const char prefix[] = "PARTNAME=";

		if (strncmp(line, prefix, sizeof(prefix) - 1) != 0)
			continue;

		line[strcspn(line, "\r\n")] = '\0';
		strcpy(partname, line + sizeof(prefix) - 1);
		break;
	}

	fclose(file);
}

static int read_partition_info(const char *partition_name, struct partition_info *partition)
{
	char path[PATH_MAX + 32];
	char value[32];

	strcpy(partition->name, partition_name);

	sprintf(path, "/sys/class/block/%s/start", partition_name);
	if (read_sysfs_file(path, value, sizeof(value)) < 0 ||
	    parse_u64(value, &partition->start) < 0)
		return -1;

	sprintf(path, "/sys/class/block/%s/size", partition_name);
	if (read_sysfs_file(path, value, sizeof(value)) < 0 ||
	    parse_u64(value, &partition->size) < 0)
		return -1;

	read_partition_partname(partition_name, partition->partname);
	return 0;
}

static int compare_partition_start(const void *left, const void *right)
{
	const struct partition_info *a = left;
	const struct partition_info *b = right;

	if (a->start < b->start)
		return -1;
	if (a->start > b->start)
		return 1;
	return strcmp(a->name, b->name);
}

static int read_partitions(const char *device, struct partition_info *partitions, size_t max)
{
	const char *device_name = basename_ptr(device);
	struct dirent *entry;
	DIR *dir;
	size_t count = 0;

	dir = opendir("/sys/class/block");
	if (!dir)
		return -1;

	while ((entry = readdir(dir)) != NULL) {
		if (count >= max)
			break;

		if (!is_partition_of_device(device_name, entry->d_name))
			continue;

		if (read_partition_info(entry->d_name, &partitions[count]) == 0)
			count++;
	}

	closedir(dir);
	qsort(partitions, count, sizeof(partitions[0]), compare_partition_start);
	return (int)count;
}

static void format_enhanced_coverage(char *buffer, uint64_t part_start,
				     uint64_t part_size, uint64_t enh_start,
				     uint64_t enh_size)
{
	uint64_t part_end = part_start + part_size;
	uint64_t enh_end = enh_start + enh_size;
	uint64_t overlap_start;
	uint64_t overlap_end;
	uint64_t overlap_size;
	char overlap_text[32];

	if (part_size == 0 || enh_size == 0 || part_end <= enh_start || enh_end <= part_start) {
		strcpy(buffer, "No");
		return;
	}

	overlap_start = part_start > enh_start ? part_start : enh_start;
	overlap_end = part_end < enh_end ? part_end : enh_end;
	overlap_size = overlap_end - overlap_start;

	if (overlap_size == part_size) {
		strcpy(buffer, "Full");
		return;
	}

	format_size(overlap_text, overlap_size * SECTOR_SIZE);
	sprintf(buffer, "Partial (%s)", overlap_text);
}

static void print_enhanced_area_map(const char *device, uint64_t enh_start,
				    uint64_t enh_size)
{
	struct partition_info partitions[MAX_PARTITIONS];
	int count;

	count = read_partitions(device, partitions, MAX_PARTITIONS);
	if (count <= 0) {
		printf("eMMC User Area Map\n");
		printf("No partition information available from sysfs\n\n");
		return;
	}

	printf("eMMC User Area Map\n");
	printf("%-34s  %-23s  %-12s  %s\n", "Partition", "Sectors", "Size",
	       "Enhanced area");
	printf("%-34s  %-23s  %-12s  %s\n", "---------", "-------", "----",
	       "-------------");

	for (int i = 0; i < count; i++) {
		char partition_text[PARTITION_TEXT_SIZE];
		char range_text[64];
		char size_text[32];
		char coverage_text[48];

		if (partitions[i].partname[0]) {
			snprintf(partition_text, sizeof(partition_text), "%s (%s)",
				 partitions[i].name, partitions[i].partname);
		} else {
			snprintf(partition_text, sizeof(partition_text), "%s",
				 partitions[i].name);
		}

		format_sector_range(range_text, partitions[i].start, partitions[i].size);
		format_size(size_text, partitions[i].size * SECTOR_SIZE);
		format_enhanced_coverage(coverage_text, partitions[i].start,
					 partitions[i].size,
					 enh_start, enh_size);

		printf("%-34s  %-23s  %-12s  %s\n", partition_text, range_text,
		       size_text, coverage_text);
	}

	printf("\n");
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

static int enhanced_area_is_active(const uint8_t ext_csd[EXT_CSD_SIZE])
{
	return (ext_csd[EXT_CSD_PARTITIONING_SUPPORT] &
		EXT_CSD_PARTITIONING_SUPPORT_ENH_ATTRIBUTE) != 0 &&
	       ext_csd[EXT_CSD_PARTITION_SETTING_COMPLETED] == 0x01 &&
	       (ext_csd[EXT_CSD_PARTITION_ATTRIBUTE] &
		EXT_CSD_PARTITION_ATTRIBUTE_ENH_USR) != 0 &&
	       read_le24(&ext_csd[EXT_CSD_ENH_SIZE_MULT]) != 0;
}

static uint64_t enhanced_area_size_bytes(const uint8_t ext_csd[EXT_CSD_SIZE])
{
	return (uint64_t)read_le24(&ext_csd[EXT_CSD_ENH_SIZE_MULT]) *
	       ext_csd[EXT_CSD_HC_WP_GRP_SIZE] *
	       ext_csd[EXT_CSD_HC_ERASE_GRP_SIZE] * HC_ERASE_UNIT_SIZE;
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

static void print_enhanced_area_rows(const uint8_t ext_csd[EXT_CSD_SIZE],
				     uint64_t enh_size_sectors)
{
	uint32_t enh_start_addr = read_le32(&ext_csd[EXT_CSD_ENH_START_ADDR]);
	uint32_t enh_size_mult = read_le24(&ext_csd[EXT_CSD_ENH_SIZE_MULT]);
	uint32_t max_enh_size_mult = read_le24(&ext_csd[EXT_CSD_MAX_ENH_SIZE_MULT]);
	uint64_t wp_grp_bytes = (uint64_t)ext_csd[EXT_CSD_HC_WP_GRP_SIZE] *
				HC_ERASE_UNIT_SIZE;
	uint64_t enh_size_bytes = enhanced_area_size_bytes(ext_csd);
	uint64_t max_enh_size_bytes =
		(uint64_t)max_enh_size_mult * ext_csd[EXT_CSD_HC_WP_GRP_SIZE] *
		ext_csd[EXT_CSD_HC_ERASE_GRP_SIZE] * HC_ERASE_UNIT_SIZE;
	char value_text[32];
	char range_text[64];
	char size_text[32];
	char notes_text[96];

	print_hex_row("PARTITIONING_SUPPORT",
		      ext_csd[EXT_CSD_PARTITIONING_SUPPORT],
		      "Enhanced attribute supported");
	print_hex_row("PARTITION_SETTING_COMPLETED",
		      ext_csd[EXT_CSD_PARTITION_SETTING_COMPLETED],
		      "Partitioning finalized");
	print_hex_row("PARTITION_ATTRIBUTE",
		      ext_csd[EXT_CSD_PARTITION_ATTRIBUTE],
		      "Enhanced attribute set for user area");

	snprintf(value_text, sizeof(value_text), "0x%08x", enh_start_addr);
	print_row("ENH_START_ADDR", value_text, "Enhanced area start sector");

	snprintf(value_text, sizeof(value_text), "0x%08x", enh_size_mult);
	format_size(size_text, enh_size_bytes);
	snprintf(notes_text, sizeof(notes_text), "Enhanced area size multiplier (%s)",
		 size_text);
	print_row("ENH_SIZE_MULT", value_text, notes_text);

	format_sector_range(range_text, enh_start_addr, enh_size_sectors);
	print_row("Enhanced area sectors", range_text,
		  "Calculated start-end sector range");

	if (max_enh_size_mult != 0) {
		snprintf(value_text, sizeof(value_text), "0x%08x", max_enh_size_mult);
		format_size(size_text, max_enh_size_bytes);
		snprintf(notes_text, sizeof(notes_text), "Maximum enhanced area size (%s)",
			 size_text);
		print_row("MAX_ENH_SIZE_MULT", value_text, notes_text);
	}

	print_hex_row("HC_WP_GRP_SIZE", ext_csd[EXT_CSD_HC_WP_GRP_SIZE],
		      "Write protect group multiplier");
	print_hex_row("HC_ERASE_GRP_SIZE", ext_csd[EXT_CSD_HC_ERASE_GRP_SIZE],
		      "High-capacity erase group multiplier");

	format_size(size_text, wp_grp_bytes);
	print_row("WP group size", size_text, "HC_WP_GRP_SIZE x 512 KiB");

	format_size(size_text, enh_size_bytes);
	print_row("Enhanced area size", size_text, "Calculated from EXT_CSD");
}

static void print_device_report(const char *device, const struct identity_info *identity,
				const uint8_t ext_csd[EXT_CSD_SIZE],
				uint64_t enh_size_sectors)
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

	if (enh_size_sectors != 0)
		print_enhanced_area_rows(ext_csd, enh_size_sectors);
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
	uint32_t enh_start_addr = 0;
	uint64_t enh_size_sectors = 0;

	read_identity_attrs(device, &identity);

	if (read_ext_csd(device, ext_csd) < 0) {
		fprintf(stderr, "Error: failed to read EXT_CSD from %s: %s\n",
			device, strerror(errno));
		return 1;
	}

	if (enhanced_area_is_active(ext_csd)) {
		enh_start_addr = read_le32(&ext_csd[EXT_CSD_ENH_START_ADDR]);
		enh_size_sectors = enhanced_area_size_bytes(ext_csd) / SECTOR_SIZE;
	}

	print_device_report(device, &identity, ext_csd, enh_size_sectors);

	if (enh_size_sectors != 0)
		print_enhanced_area_map(device, enh_start_addr, enh_size_sectors);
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
