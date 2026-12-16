CC 		= ia16-elf-gcc
OBJCPY	= ia16-elf-objcopy
LD		= ia16-elf-ld
CFLAGS	+= -mcmodel=small -mprotected-mode -march=i286 -fno-ident
LDFLAGS = -nostdlib -L$(shell dirname $$($(CC) $(CFLAGS) -print-libgcc-file-name)) --script=$(TOPSRC)/i286/link.ld -s -S -A --strip-all --no-check-sections

FILES-$(CONFIG_COMDEVS)	+= i286/isa/comdev.c
FILES-$(CONFIG_FPU)		+= i286/isa/npudev.c
FILES-$(CONFIG_QEMUCONS) += i286/isa/debugcon.c

OBJS	= $(addprefix $(TOPSRC)/, $(addsuffix .o, $(basename $(FILES)))) $(FILES-y:.c=.o)

all: $(OBJS)
	$(LD) $(LDFLAGS) $(OBJS) -lgcc -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $^ -o $@

%.o: %.S
	$(CC) $(CFLAGS) -D_ASM -c $^ -o $@

clean:
	rm $(OBJS) $(TARGET) $(TOPSRC)/sys/machdef.h $(TOPSRC)/mbloader 2>/dev/null || true

multiboot:
	gcc -m32 -ffreestanding -fno-stack-protector -fno-stack-check -O2 -fno-PIC -fno-PIE -Wall -Wpedantic -c $(TOPSRC)/i286/mbstub/load.c -o $(TOPSRC)/i286/mbstub/load.o
	gcc -m32 -ffreestanding -fno-stack-protector -fno-stack-check -O2 -fno-PIC -fno-PIE -Wall -Wpedantic -c $(TOPSRC)/i286/mbstub/start.S -o $(TOPSRC)/i286/mbstub/start.o
	ld -nostdlib -melf_i386 --script=$(TOPSRC)/i286/mbstub/linker.ld $(TOPSRC)/i286/mbstub/load.o $(TOPSRC)/i286/mbstub/start.o -o mbloader
	
qemu: multiboot all
	qemu-system-i386 --no-shutdown --no-reboot -m 8M -debugcon stdio -kernel $(TOPSRC)/mbloader -initrd $(TOPSRC)/vmunix -d int -M smm=off
	rm $(TOPSRC)/i286/mbstub/load.o $(TOPSRC)/i286/mbstub/start.o $(TOPSRC)/mbloader 2>/dev/null || true