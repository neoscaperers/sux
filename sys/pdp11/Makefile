CC 		= pdp11-aout-gcc
OBJCPY	= pdp11-aout-objcopy
LD		= pdp11-aout-ld
CFLAGS	+= -m45 -msoft-float
LDFLAGS = --imagic -nostdlib -L$(shell dirname $$($(CC) -m45 -msoft-float -print-libgcc-file-name)) --script=$(TOPSRC)/pdp11/link.ld --strip-all

all: linkmach $(OBJS)
	$(LD) $(LDFLAGS) $(OBJS) -lgcc -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $^ -o $@

%.o: %.S
	$(CC) $(CFLAGS) -D_ASM -c $^ -o $@

linkmach:
	ln -sf $(TOPSRC)/pdp11/machdef.h $(TOPSRC)/sys/machdef.h

clean:
	rm $(OBJS) $(TARGET) 2>/dev/null || true
	unlink $(TOPSRC)/sys/machdef.h

simh: all
	python3 $(TOPSRC)/aout2simh.py