CC = i386-elf-gcc
AS = i386-elf-as
NASM = nasm

CFLAGS = -m32 -O0 -nodefaultlibs -fcf-protection=none -fno-builtin \
         -fno-stack-protector -fPIC -masm=intel
ASFLAGS = -m32
NASMFLAGS = -f elf32
INCLUDE_PATH = -I../OS/libc/ -I./include
LIBS =

output_libc := libc

LIBC_C   := $(wildcard src/libc_src/*.c) $(wildcard src/libc_src/sys/*.c)
LIBC_S   := $(wildcard src/libc_src/*.S) $(wildcard src/libc_src/sys/*.S)
LIBC_ASM := $(wildcard src/libc_src/*.asm) $(wildcard src/libc_src/sys/*.asm)

LIBC_OBJS := $(LIBC_C:.c=.o) $(LIBC_S:.S=.o) $(LIBC_ASM:.asm=.o)

%.o : %.c
	$(CC) $(INCLUDE_PATH) $(CFLAGS) -c $< -o $@

# .S goes through the compiler driver so cpp runs first
%.o : %.S
	$(CC) $(INCLUDE_PATH) $(ASFLAGS) -c $< -o $@

%.o : %.asm
	$(NASM) $(NASMFLAGS) $< -o $@

.PHONY: build build_libc build_math build_gwoslib build_exec clean

build_libc: $(LIBC_OBJS)
	@mkdir -p lib
	ar -rcs lib/$(output_libc).a $(LIBC_OBJS)

build_math:
	$(MAKE) -C ./src/fdlibm all
	cp ./src/fdlibm/libm.a ./lib/libm.a
	cp ./src/fdlibm/fdlibm.h ./include/math.h

build_gwoslib:
	$(MAKE) -C ./src/libgwos_src build
	cp ./src/libgwos_src/libgwos.a ./lib/libgwos.a

build_exec:
	$(MAKE) -C ./src/libexec build
	cp ./src/libexec/libexec.a ./lib/libexec.a

build: build_libc build_math build_gwoslib build_exec
	@echo "Built"

clean:
	-rm -f $(LIBC_OBJS) lib/$(output_libc).a