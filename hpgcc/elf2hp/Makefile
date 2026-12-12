#you must first install ELFIO in /usr/local/include
# if you want to compile this program
CC=gcc
C_FLAGS= -Wall -O3 -I/usr/local/include


install: all

all: elf2hp 

clean:
	rm -rf elf2hp.exe
	rm -rf *.o

archive: clean
	cd ..; tar cjvf elf2hp.tar.bz2 elf2hp


#elf2hp_old: elf2hp_old.c
#	gcc $(C_FLAGS) $< -o $@


elf2hp: elf2hp.c
	gcc $(C_FLAGS) $< -o $@ /usr/local/lib/libelf.a

# -mwindows -mno-cygwin
#	-nostartfiles -liberty -lintl -lcygipc -lcygwin \
#	/usr/lib/crt0.o /usr/lib/gcc-lib/i686-pc-cygwin/3.3.1/crtbegin.o \
#	/usr/lib/gcc-lib/i686-pc-cygwin/3.3.1/crtend.o


hexdump: hexdump.c
	gcc $(C_FLAGS) $< -o $@

convert: convert.c
	gcc $(C_FLAGS) $< -o $@

HPpatch: HPpatch.c
	gcc $(C_FLAGS) $< -o $@

