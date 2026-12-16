TOPSRC	= $(shell pwd)
FILES 	= $(shell cat $(TOPSRC)/$(PORT)/files)
FILES	+= $(shell cat $(TOPSRC)/kern/files)
CFLAGS	= -nostdlib -ffreestanding -s -I$(TOPSRC) -I$(TOPSRC)/$(PORT) -D_KERN -Wpedantic -Werror -O2

-include .config

TARGET	= $(CONFIG_KEXECNAME)

export *

include $(TOPSRC)/$(PORT)/Makefile

.PHONY: menuconfig cleanconfig genconfig

menuconfig:
	menuconfig Kconfig

genconfig:
	genconfig --header-path $(TOPSRC)/sys/autoconf.h Kconfig

cleanconfig:
	rm -f $(TOPSRC)/sys/autoconf.h $(TOPSRC)/.config* 2>/dev/null || true
