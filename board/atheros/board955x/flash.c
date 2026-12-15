#include <common.h>
#include <config.h>
#include <asm/types.h>
#include <flash.h>

#ifndef CONFIG_ATH_NAND_BR

#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#define ID_MASK         		0xffff
#define MANUFACTURER_ID(id) 	((id >> 16) & ID_MASK)
#define DEVICE_ID(id)       	(id & ID_MASK)


/* Manufacturers */
#define MANUFACTURER_ST 		0x0020
#define MANUFACTURER_WINBOND	0x00ef
#define MANUFACTURER_SST		0x00bf
#define MANUFACTURER_MXIC		0x00c2
#define MANUFACTURER_SPANSION	0x0001
#define MANUFACTURER_EON		0x001c

/* device id */
#define W25Q64					0x4017

/* SPANSION */
#define S25FL064A          		0x0216
#define S25FL128P          		0x2018

#define SIZE_4KiB				0x1000	/*dbs: add 2010-8-26*/
#define SIZE_64KiB      		0x10000

#define SIZE_64MiB              0x4000000
#define SIZE_32MiB              0x2000000
#define SIZE_16MiB              0x1000000
#define SIZE_8MiB       		0x800000
#define SIZE_4MiB       		0x400000
#define SIZE_2MiB       		0x200000

/* define SPI mode */
#define SPI_STD_RD				0x0
#define SPI_STD_FAST_RD			0x1
#define SPI_FAST_RD_DUAL_O		0x2
#define SPI_FAST_RD_DUAL_IO		0x3
#define SPI_FAST_RD_QUAD_O		0x4
#define SPI_FAST_RD_QUAD_IO		0x5
#define SPI_BURST_RD_QUAD_IO	0x6

struct spi_flash_info {
	const u16 mfr_id;
	const u16 dev_id;
	const u16 extra_id;
	const char *name;
	const int DeviceSize;
	const int EraseSize;
	int mode;
};

static struct spi_flash_info flash_tables[] = {
	{
		mfr_id: MANUFACTURER_WINBOND,
		dev_id: W25Q64,
		name: "Winbond W25Q64",
		DeviceSize: SIZE_8MiB,
		EraseSize: SIZE_64KiB,
		mode: SPI_FAST_RD_QUAD_IO,
	},
	{
		mfr_id: MANUFACTURER_SPANSION,
		dev_id: S25FL064A,
		name: "S25FL064A",
		DeviceSize: SIZE_8MiB,
		EraseSize: SIZE_64KiB,
		mode: SPI_STD_FAST_RD,
	},	
	{
		mfr_id: MANUFACTURER_SPANSION,
		dev_id: S25FL128P,
		name: "S25FL128P",
		DeviceSize: SIZE_16MiB,
		EraseSize: SIZE_64KiB,
		mode: SPI_STD_FAST_RD,
	}
};

extern unsigned int board955x_flashid;

/*
 * sets up flash_info and returns size of FLASH (bytes)
 */
unsigned long
flash_get_geom (flash_info_t *flash_info)
{
	int i;

/* 
 * By	wuzhiqin, 2013-2-17
 */
#if 0
	/* XXX this is hardcoded until we figure out how to read flash id */

	flash_info->flash_id = FLASH_M25P64;
	flash_info->size = CFG_FLASH_SIZE; /* bytes */
	flash_info->sector_count = flash_info->size / CFG_FLASH_SECTOR_SIZE;

	for (i = 0; i < flash_info->sector_count; i++) {
		flash_info->start[i] = CFG_FLASH_BASE +
					(i * CFG_FLASH_SECTOR_SIZE);
		flash_info->protect[i] = 0;
	}
#else
	u32 flash_id;

	flash_info->flash_id = FLASH_M25P64;
	flash_info->size = CFG_FLASH_SIZE; /* bytes */
	flash_info->sector_count = flash_info->size / CFG_FLASH_SECTOR_SIZE;

	flash_info->flash_id = board955x_flashid;

	/* get flash UID len and get function */
	for (i = 0; i < ARRAY_SIZE(flash_tables); i++) 
	{
		if ((MANUFACTURER_ID(flash_info->flash_id) == flash_tables[i].mfr_id) &&
		    (DEVICE_ID(flash_info->flash_id) == flash_tables[i].dev_id)) 
		{
			printf("%s recongnized...\n", flash_tables[i].name);
			flash_info->size = flash_tables[i].DeviceSize;
			flash_info->sector_count = flash_tables[i].DeviceSize / flash_tables[i].EraseSize;
			break;
		}
	}

	for (i = 0; i < flash_info->sector_count; i++) {
		flash_info->start[i] = CFG_FLASH_BASE +
					(i * CFG_FLASH_SECTOR_SIZE);
		flash_info->protect[i] = 0;
	}
#endif

	printf ("flash size %dMB, sector count = %d\n",
			FLASH_SIZE, flash_info->sector_count);

	return (flash_info->size);
}
#endif /* CONFIG_ATH_NAND_BR */
