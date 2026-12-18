# Increase this if size-related issues pop up
KERNEL_SIZE_KB = 32

CC = i386-elf-gcc
CFLAGS ?= \
-Iinclude \
-Iarch/x86/include \
-ffreestanding -fno-stack-protector \
-fpic \
-Os -march=i386 -m32 \
-Wall -Wno-address-of-packed-member \
-DKSIZE=$(KERNEL_SIZE_KB) -fno-delete-null-pointer-checks -g

AS = i386-elf-as
AFLAGS ?= --32 -march=i386

LDFLAGS ?= -nostdlib -no-pie -Wl,-z,stack-size=16384 -Wl,-Map=kernel.map -g
LIBS ?= -lgcc

OBJS = \
arch/x86/boot.o \
arch/x86/kthread.o \
arch/x86/kt_ctx.o \
arch/x86/arch.o \
arch/x86/interrupts.o \
arch/x86/io.o \
arch/x86/mm.o \
block/block.o \
drivers/drivers.o \
drivers/ata.o \
drivers/pci.o \
drivers/pic.o \
drivers/pit.o \
drivers/ps2.o \
drivers/serial.o \
drivers/vga.o \
fs/ext2.o \
kernel/kcall.o \
kernel/kernel.o \
kernel/kevent.o \
kernel/klog.o \
kernel/kmalloc.o \
kernel/kshell.o \
kernel/kthread.o \
lib/list/dllist.o \
lib/ringbuffer/ringbuffer.o \
lib/stdio/printf.o \
lib/stdio/putc.o \
lib/stdio/puts.o \
lib/stdio/setcolor.o \
lib/string/memcmp.o \
lib/string/memcpy.o \
lib/string/memmove.o \
lib/string/memset.o \
lib/string/strcat.o \
lib/string/strchr.o \
lib/string/strcmp.o \
lib/string/strcpy.o \
lib/string/strdup.o \
lib/string/strlen.o \
lib/string/strspn.o \
lib/string/strtok.o

HEADERS = \
arch/x86/include/arch.h \
arch/x86/include/ctx.h \
arch/x86/include/io.h \
arch/x86/include/mm.h \
arch/x86/include/stddef.h \
arch/x86/interrupts.h \
include/block/block.h \
include/drivers/drivers.h \
include/drivers/ata.h \
include/drivers/pci.h \
include/drivers/pic.h \
include/drivers/pit.h \
include/drivers/ps2.h \
include/drivers/serial.h \
include/drivers/vga.h \
include/fs/ext2.h \
include/fs/vfs.h \
include/kernel/dllist.h \
include/kernel/kcall.h \
include/kernel/kevent.h \
include/kernel/klog.h \
include/kernel/kmalloc.h \
include/kernel/kshell.h \
include/kernel/kthread.h \
include/kernel/ringbuffer.h \
include/ansi.h \
include/stdio.h \
include/string.h

BIOS_OBJS = \
boot/bios/boot.o

.PHONY: clean test bios usr docs

os.img: $(BIOS_OBJS) kernel.bin usr
	cat $(BIOS_OBJS) kernel.bin usr/main.bin > $@

usr:
	$(MAKE) -C usr

kernel.bin: arch/x86/linker.ld $(OBJS)
	$(CC) $(LDFLAGS) -T $^ $(LIBS) -o $(basename $@).elf
	i386-elf-objcopy -O binary $(basename $@).elf $(basename $@).obj
	cp $(basename $@).obj $@
	truncate -s 32K $@

test: os.img kernel.dump disk.img disk2.img
	qemu-system-i386 -D qemu.log -d int \
		--no-reboot --no-shutdown \
		-machine pc \
		-fda $< \
		-drive file=disk.img,if=none,id=drive1,format=raw \
		-device ide-hd,drive=drive1,bus=ide.0 \
		-drive file=disk2.img,if=none,id=drive2,format=raw \
		-device ide-hd,drive=drive2,bus=ide.1 \
		$(if $(DISPLAY),,-nographic -serial mon:stdio)

debug: os.img kernel.dump disk.img
	qemu-system-i386 -D qemu.log -d int \
		--no-reboot --no-shutdown \
		-fda $< -hda disk.img \
		$(if $(DISPLAY),,-nographic -serial mon:stdio) \
		-s -S

docs: Doxyfile
	doxygen

kernel.dump: $(BIOS_OBJS) kernel.bin
	objdump -b binary -mi8086 --adjust-vma=0x7C00 -D $(BIOS_OBJS) > $@
	i386-elf-objdump -S kernel.elf >> $@

disk.img:
	qemu-img create -f raw $@ 1G
	mkfs.ext2 $@

	@set -e; \
	MNT=../disk; \
	trap 'mountpoint -q $$MNT && sudo umount $$MNT' EXIT; \
	if mountpoint -q $$MNT; then \
		sudo umount $$MNT; \
	fi; \
	sudo mount -o loop,rw,sync,X-mount.mkdir $@ $$MNT; \
	sudo chown -R 1000:1000 $$MNT; \
	cp -r ./* $$MNT/

disk2.img:
	qemu-img create -f raw $@ 32M
	mkfs.ext2 $@

	@set -e; \
	MNT=../disk; \
	trap 'mountpoint -q $$MNT && sudo umount $$MNT' EXIT; \
	if mountpoint -q $$MNT; then \
		sudo umount $$MNT; \
	fi; \
	sudo mount -o loop,rw,sync,X-mount.mkdir $@ $$MNT; \
	sudo chown -R 1000:1000 $$MNT; \
	cp -r lib/* $$MNT/

%.o: %.S
	$(AS) $(AFLAGS) $< -o $@

%.o: %.asm
	nasm -dKSIZE=$(KERNEL_SIZE_KB) $< -fbin -o $@ 

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(MAKE) -C usr clean
	rm -rf docs/ kernel.dump os.img disk.img $(OBJS) kernel.bin kernel.elf kernel.obj kernel.map boot/bios/boot.o qemu.log
