CC 		= ia16-elf-gcc
OBJCPY	= ia16-elf-objcopy
LD		= ia16-elf-ld
CFLAGS	+= -mcmodel=small -mprotected-mode -march=i286 -fno-ident
LDFLAGS = -nostdlib -L$(shell dirname $$($(CC) -print-libgcc-file-name)) --script=$(TOPSRC)/i286/link.ld -s -S -A --strip-all --no-check-sections

all: linkmach $(OBJS)
	$(LD) $(LDFLAGS) $(OBJS) -lgcc -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $^ -o $@

%.o: %.S
	$(CC) $(CFLAGS) -D_ASM -c $^ -o $@

linkmach:
	ln -sf $(TOPSRC)/i286/machdef.h $(TOPSRC)/sys/machdef.h

clean:
	rm $(OBJS) $(TARGET) 2>/dev/null || true
	unlink $(TOPSRC)/sys/machdef.h

multiboot:
	gcc -m32 -ffreestanding -fno-stack-protector -fno-stack-check -O2 -fno-PIC -fno-PIE -Wall -Wpedantic -c $(TOPSRC)/i286/mbstub/load.c -o $(TOPSRC)/i286/mbstub/load.o
	gcc -m32 -ffreestanding -fno-stack-protector -fno-stack-check -O2 -fno-PIC -fno-PIE -Wall -Wpedantic -c $(TOPSRC)/i286/mbstub/start.S -o $(TOPSRC)/i286/mbstub/start.o
	ld -nostdlib -melf_i386 --script=$(TOPSRC)/i286/mbstub/linker.ld $(TOPSRC)/i286/mbstub/load.o $(TOPSRC)/i286/mbstub/start.o -o mbloader
	
qemu: multiboot all
	qemu-system-i386 --no-shutdown --no-reboot -monitor stdio -kernel $(TOPSRC)/mbloader -initrd $(TOPSRC)/vmunix -d int -M smm=off
	rm $(TOPSRC)/i286/mbstub/load.o $(TOPSRC)/i286/mbstub/start.o $(TOPSRC)/mbloader 2>/dev/null || true