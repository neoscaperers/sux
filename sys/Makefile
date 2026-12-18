
TOPSRC	= $(shell pwd)
FILES 	= $(shell cat $(TOPSRC)/$(PORT)/files)
FILES	+= $(shell cat $(TOPSRC)/kern/files)
CFLAGS	= -nostdlib -ffreestanding -s -I$(TOPSRC) -I$(TOPSRC)/$(PORT) -D_KERN -Wpedantic -Werror -O2
OBJS	= $(addprefix $(TOPSRC)/, $(addsuffix .o, $(basename $(FILES))))

-include .config

TARGET	= $(CONFIG_KEXECNAME)

.PHONY: menuconfig cleanconfig genconfig

include $(TOPSRC)/$(PORT)/Makefile

menuconfig:
	menuconfig Kconfig

genconfig:
	genconfig --header-path $(TOPSRC)/sys/autoconf.h Kconfig

cleanconfig:
	rm -f $(TOPSRC)/sys/autoconf.h $(TOPSRC)/.config* 2>/dev/null || true

cleanall: cleanconfig clean