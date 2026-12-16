// SPDX-License-Identifier: GPL-2.0+
/*
 * file	       test_mode.c
 * brief	This is for uboot test_mode option.
 * author	Wang Wenjing
 * version	1.0.1
 * date		10Jul21
 */

#include <common.h>
#include <command.h>
static int set_rx(cmd_tbl_t *cmdtp, int flag, int argc, char * const argv[])
{
	if (argc != 2)
	{	
		return CMD_RET_USAGE;
	}
	if (strncmp(argv[1], "enable", 6) == 0)
	{
		setenv("test_mode","enable");
	}else if (strncmp(argv[1], "disable", 7) == 0)
	{
		setenv("test_mode","disable");
	}else {
		printf("Only support \"enable\" and \"disable\"\n");
	}
	return 0;
}

U_BOOT_CMD(
	test_mode,	2,	1,	set_rx,
	"set test mode",
	" enable\n - Enable test mode\n"
	"test_mode disable\n - Disable test mode\n"
	"default: disable\n"
);
