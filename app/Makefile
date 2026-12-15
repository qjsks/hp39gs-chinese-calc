TARGET ?= arm-none-eabi
CC := $(TARGET)-gcc
LD := $(TARGET)-ld
ELF2HP ?= elf2hp
HPGCC ?= ..

CFLAGS := -std=c99 -Wall -Os -I$(HPGCC)/include -I. \
	-mtune=arm920t -mcpu=arm920t -mlittle-endian -fomit-frame-pointer

crt0.o: CFLAGS += -msingle-pic-base -fpic -mpic-register=r10 -msoft-float

LDFLAGS := -L$(HPGCC)/lib -T $(HPGCC)/lib/MMUld.script \
	-lwin -lggl -lhpg -lhplib -lgcc

SRC := main.c crt0.c hp39kbd.c
OBJ := $(SRC:.c=.o)

all: app.hp

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

app.elf: $(OBJ)
	$(CC) $(CFLAGS) -nostartfiles -T $(HPGCC)/lib/MMUld.script $(OBJ) $(HPGCC)/lib/libwin.a $(HPGCC)/lib/libggl.a $(HPGCC)/lib/libhpg.a $(HPGCC)/lib/libhplib.a -o $@

app.hp: app.elf
	$(ELF2HP) $< $@

clean:
	rm -f $(OBJ) app.elf app.hp
