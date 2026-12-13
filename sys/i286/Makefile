CC 		= ia16-elf-gcc
OBJCPY	= ia16-elf-objcopy
LD		= ia16-elf-ld
CFLAGS	+= -mcmodel=small -mprotected-mode -march=i286
LDFLAGS = -nostdlib --script=$(TOPSRC)/i286/link.ld --strip-all --no-check-sections

all: linkmach $(OBJS)
	$(LD) $(LDFLAGS) $(OBJS) -lgcc -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $^ -o $@

%.o: %.S
	$(CC) $(CFLAGS) -D_ASM -c $^ -o $@

linkmach:
	ln -sf $(TOPSRC)/i286/machdef.h $(TOPSRC)/sys/machdef.h

clean:
	unlink $(TOPSRC)/sys/machdef.h
	rm $(OBJS) $(TARGET)

simh: all
	python3 $(TOPSRC)/aout2simh.py