# Makefile for nvrammngr lib.
# This lib is needed for tplink firmware recovery function support.
#

include $(TOPDIR)/config.mk

LIB	= libnvrammngr.a

OBJS = rsaVerify.o bigNumber.o shaAndSha512.o

ifeq ($(ON_BOARD_SPI_FLASH_COMPONENT),y)
OBJS +=  nm_api.o nm_fwup.o nm_lib.o sysProductInfo.o  md5.o
endif

#CFLAGS += -DCONFIG_LZMA=1
CFLAGS += -DCFG_DOUBLE_BOOT_FACTORY


$(LIB):	.depend $(OBJS)
	$(AR) crv $@ $(OBJS)


.depend:	Makefile $(OBJS:.o=.c)
		$(CC) -M $(CFLAGS) $(OBJS:.o=.c) > $@

sinclude .depend
