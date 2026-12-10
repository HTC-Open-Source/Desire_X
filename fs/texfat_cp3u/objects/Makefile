# Rules for making the exFAT driver.
#
# Copyright (c) 2009-2012 Anton Altaparmakov & Tuxera Inc. All rights reserved.
#
# You can set various options for the exFAT driver here:

# Set the version number string.
CONFIG_EXFAT_VERSION = 3012.4.31

# Set this to the name of the generated file system you want.  This will also
# become the kernel module name.  Normally this is just "exfat".
CONFIG_EXFAT_NAME = texfat

# Set the below to the default NLS option to use.  If commented out the driver
# will use the kernel wide default provided by CONFIG_NLS_DEFAULT.  Usually the
# desired value is utf8.  Note the kernel will need to have this NLS character
# set enabled otherwise mounting will fail.  You can override this default at
# mount time by supplying the nls=charset mount option.
CONFIG_EXFAT_NLS_DEFAULT = utf8

# Set the below to the default ioblocksize option to use (in bytes).  If
# commented out the driver will use the kernel wide default which is the
# PAGE_SIZE of the machine which on most normal PCs is 4096 bytes.  You can
# override this default at mount time by supplying the ioblocksize=size mount
# option where size is the desired ioblocksize.
CONFIG_EXFAT_IOBLOCKSIZE_DEFAULT = 131072

# Uncomment the below to get debugging code compiled in.  Note this will slow
# down the driver so do not enable it for production / performance testing.
#CONFIG_EXFAT_DEBUG = y

# Uncomment the below to enable the readpages related code.
CONFIG_EXFAT_READPAGES = y

# Uncomment the below to enable the writepages related code.
CONFIG_EXFAT_WRITEPAGES = y

# Set the below to the default, minimum size to use for read and write
# iostreaming (in bytes).  If commented out the driver will always try to use
# iostreaming when it is enabled.  Note this does not affect real O_DIRECT i/o
# requests as they are always, unconditonally done using iostreaming.  You can
# override this default at mount time by supplying the
# min_iostreaming_read_iosize=size (aka
# mon_nocache_read_iosize=size aka min_directio_read_iosize=size) and
# min_iostreaming_write_iosize=size (aka
# mon_nocache_write_iosize=size aka min_directio_write_iosize=size) mount
# options where size is the desired minimum size to use for iostreaming.
CONFIG_EXFAT_MIN_NOCACHE_READ_IOSIZE_DEFAULT = 131072
CONFIG_EXFAT_MIN_NOCACHE_WRITE_IOSIZE_DEFAULT = 65536

CONFIG_EXFAT_FS = m

obj-$(CONFIG_EXFAT_FS) += $(CONFIG_EXFAT_NAME).o

$(CONFIG_EXFAT_NAME)-objs :=	aops.o \
				bitmap.o \
				chain.o \
				compat.o \
				debug.o \
				dir.o \
				fat.o \
				file.o \
				inode.o \
				lcnalloc.o \
				namei.o \
				super.o \
				sysctl.o \
				time.o \
				unistr.o

EXTRA_CFLAGS = -DEXFAT_NAME=\"$(CONFIG_EXFAT_NAME)\"

ifneq ($(EXFAT_VERSION),)
ifneq ($(EXFAT_VERSION),"")
EXTRA_CFLAGS += -DEXFAT_VERSION=\"$(EXFAT_VERSION)\"
else
EXTRA_CFLAGS += -DEXFAT_VERSION=\"$(CONFIG_EXFAT_VERSION)\"
endif
else
EXTRA_CFLAGS += -DEXFAT_VERSION=\"$(CONFIG_EXFAT_VERSION)\"
endif

EXTRA_CFLAGS += -Werror

ifneq ($(CONFIG_EXFAT_NLS_DEFAULT),)
ifneq ($(CONFIG_EXFAT_NLS_DEFAULT),"")
EXTRA_CFLAGS += -DEXFAT_NLS_DEFAULT=\"$(CONFIG_EXFAT_NLS_DEFAULT)\"
endif
endif

ifneq ($(CONFIG_EXFAT_IOBLOCKSIZE_DEFAULT),)
ifneq ($(CONFIG_EXFAT_IOBLOCKSIZE_DEFAULT),"")
EXTRA_CFLAGS += -DEXFAT_IOBLOCKSIZE_DEFAULT=$(CONFIG_EXFAT_IOBLOCKSIZE_DEFAULT)
endif
endif

ifeq ($(CONFIG_EXFAT_DEBUG),y)
EXTRA_CFLAGS += -DDEBUG -ggdb3
endif

ifeq ($(CONFIG_EXFAT_READPAGES),y)
	EXTRA_CFLAGS += -DEXFAT_READPAGES
endif

ifeq ($(CONFIG_EXFAT_WRITEPAGES),y)
	EXTRA_CFLAGS += -DEXFAT_WRITEPAGES
endif

ifneq ($(CONFIG_EXFAT_MIN_NOCACHE_READ_IOSIZE_DEFAULT),)
ifneq ($(CONFIG_EXFAT_MIN_NOCACHE_READ_IOSIZE_DEFAULT),"")
EXTRA_CFLAGS += -DEXFAT_MIN_NOCACHE_READ_IOSIZE_DEFAULT=$(CONFIG_EXFAT_MIN_NOCACHE_READ_IOSIZE_DEFAULT)
endif
endif

ifneq ($(CONFIG_EXFAT_MIN_NOCACHE_WRITE_IOSIZE_DEFAULT),)
ifneq ($(CONFIG_EXFAT_MIN_NOCACHE_WRITE_IOSIZE_DEFAULT),"")
EXTRA_CFLAGS += -DEXFAT_MIN_NOCACHE_WRITE_IOSIZE_DEFAULT=$(CONFIG_EXFAT_MIN_NOCACHE_WRITE_IOSIZE_DEFAULT)
endif
endif
