CC 		= pdp11-aout-gcc
OBJCPY	= pdp11-aout-objcopy
LD		= pdp11-aout-ld
LDFLAGS = --imagic -nostdlib --script=$(TOPSRC)/pdp11/link.ld --strip-all -lgcc
CFLAGS	+= -m45 -msoft-float

all: linkmach $(OBJS)
	$(LD) $(LDFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $^ -o $@

%.o: %.S
	$(CC) $(CFLAGS) -D_ASM -c $^ -o $@

linkmach:
	ln -sf $(TOPSRC)/pdp11/machdef.h $(TOPSRC)/sys/machdef.h

clean:
	rm -f $(TOPSRC)/sys/machdef.h
	rm -f $(OBJS) $(TARGET)

simh: all
	python3 $(TOPSRC)/aout2simh.py