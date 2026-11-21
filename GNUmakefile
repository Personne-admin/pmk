SHELL := /bin/bash
.SHELLFLAGS := -eu -o pipefail -c
.SUFFIXES:
.DELETE_ON_ERROR:
.DEFAULT_GOAL := all
MAKEFLAGS += --no-builtin-rules --no-builtin-variables

SELF_MAKEFILE	:= $(lastword $(MAKEFILE_LIST))
ABS_ROOT		:= $(realpath $(dir $(SELF_MAKEFILE)))

WORK_ROOT		:= $(ABS_ROOT)/build
DEPS_ROOT		:= $(WORK_ROOT)/deps

KERNEL_WORK		:= $(WORK_ROOT)/kernel

LATEST_TAG		:= $(shell git describe --tags --abbrev=0 2>/dev/null)
ifeq ($(LATEST_TAG),)
	VERSION		:= 0.0.0-dev
	BUILD_ID	:= dev
else
	FULL_DESC	:= $(shell git describe --tags 2>/dev/null)

	ifeq ($(FULL_DESC),$(LATEST_TAG))
		VERSION			:= $(LATEST_TAG)-release
		BUILD_ID		:= release
	else
		COMMIT_COUNT	:= $(shell git rev-list --count $(LATEST_TAG)..HEAD)
		VERSION			:= $(LATEST_TAG)-dev.$(COMMIT_COUNT)
		BUILD_ID 		:= dev
	endif
endif

KERNEL_OUT	:= $(KERNEL_WORK)/vmpmk
DISK_IMAGE	:= $(WORK_ROOT)/pmk-$(VERSION).img

all: kernel $(DISK_IMAGE)

kernel:
	@$(MAKE) -C $(ABS_ROOT)/kernel \
				VERSION=$(VERSION) BUILD_ID=$(BUILD_ID) \
				WORK_ROOT=$(WORK_ROOT)

LIMINE_DIR ?= $(DEPS_ROOT)/limine-binary
LIMINE_CONF ?= $(ABS_ROOT)/limine.conf
LIMINE_BRANCH ?= v11.x-binary

HDD_SIZE	?= 64

HDD_DISK_GUID := 8a3f2c4d-5b6e-4f7a-9c1d-0e2f3a4b5c6d
HDD_PARTITION_GUID := b1c2d3e4-f5a6-4b7c-8d9e-0f1a2b3c4d5e
HDD_FAT_SERIAL := 0B15FC00
HDD_SOURCE_DATE_EPOCH := 946684800
HDD_MTIME_ENV := LC_ALL=C TZ=UTC SOURCE_DATE_EPOCH=$(HDD_SOURCE_DATE_EPOCH)

$(DISK_IMAGE): $(DEPS_ROOT)/limine-binary/limine kernel $(LIMINE_CONF)
	@rm -rf $@
	@dd if=/dev/zero of=$@ bs=1M count=$(HDD_SIZE) status=none
	@sgdisk $@ -n 1:2048 -t 1:ef00 -c 1:"EFI" -U "$(HDD_DISK_GUID)" -u 1:"$(HDD_PARTITION_GUID)" -m 1 >/dev/null
	@$(HDD_MTIME_ENV) mformat -i $@@@1M -F -c 1 -h 64 -s 32 -T $$(( $(HDD_SIZE) * 2048 - 2048 - 33 )) -N $(HDD_FAT_SERIAL)
	@$(HDD_MTIME_ENV) mmd -i $@@@1M ::/EFI ::/EFI/BOOT ::/boot ::/boot/limine
	@$(HDD_MTIME_ENV) mcopy -i $@@@1M "$(LIMINE_DIR)/BOOTX64.EFI" ::/EFI/BOOT/BOOTX64.EFI
	@$(HDD_MTIME_ENV) mcopy -i $@@@1M "$(LIMINE_CONF)" ::/boot/limine/limine.conf
	@$(HDD_MTIME_ENV) mcopy -i $@@@1M "$(KERNEL_OUT)" ::/boot/vmpmk
	@"$(LIMINE_DIR)/limine" bios-install $@ >/dev/null 2>&1 || true

OVMF_VERSION := 202608-1
OVMF_URL := https://archive.archlinux.org/packages/e/edk2-ovmf/edk2-ovmf-$(OVMF_VERSION)-any.pkg.tar.zst
OVMF_PACKAGE := $(WORK_ROOT)/edk2-ovmf-$(OVMF_VERSION).pkg.tar.zst
OVMF_CODE := $(WORK_ROOT)/OVMF_CODE-$(OVMF_VERSION).fd
OVMF_VARS := $(WORK_ROOT)/OVMF_VARS-$(OVMF_VERSION).fd

$(OVMF_PACKAGE):
	@mkdir -p $(WORK_ROOT)
	@curl -fsSLo $@ $(OVMF_URL)
	@echo "bee34c6036ebd0e96562b7330d2d3ddf75e240cfc44a6d506a5ccb6390eafb91  $@" | sha256sum -c --status -

$(OVMF_CODE): $(OVMF_PACKAGE)
	@tar --zstd -xOf $< usr/share/edk2/x64/OVMF_CODE.4m.fd > $@
	@echo "2febd26c0b4cf95a636a941afa37d64a552723443ed9ac72f763f6840da98cb4  $@" | sha256sum -c --status -

$(OVMF_VARS): $(OVMF_PACKAGE)
	@tar --zstd -xOf $< usr/share/edk2/x64/OVMF_VARS.4m.fd > $@
	@echo "5d2ac383371b408398accee7ec27c8c09ea5b74a0de0ceea6513388b15be5d1e  $@" | sha256sum -c --status -

SMP ?= 4
MEM ?= 2G
QEMU_CPU ?= max
QEMU_EXTRA ?=
GDB_PORT ?= 2159

QEMU_FLAGS := \
	-cpu $(QEMU_CPU) -M q35,smm=off \
	-m $(MEM) -smp $(SMP) \
	-drive if=pflash,format=raw,readonly=on,file=$(OVMF_CODE) \
	-drive if=pflash,format=raw,file=$(OVMF_VARS) \
	-no-reboot -no-shutdown \
	-serial file:$(WORK_ROOT)/serial.log \
	-d int,cpu_reset -D $(WORK_ROOT)/qemu.log \
	-gdb tcp:127.0.0.1:$(GDB_PORT) \
	-debugcon mon:stdio $(QEMU_EXTRA) \
	-drive file=$(DISK_IMAGE),format=raw,if=none,id=disk0 \
	-device ahci,id=ahci0 -device ide-hd,drive=disk0,bus=ahci0.0

run: $(OVMF_CODE) $(OVMF_VARS) all
	@qemu-system-x86_64 $(QEMU_FLAGS)

debug: $(OVMF_CODE) $(OVMF_VARS) all
	@if ss -Htln "sport = :$(GDB_PORT)" | grep -q .; then \
		echo "[QEMU] port $(GDB_PORT) already in use" >&2; exit 1; \
	fi
	@echo "[QEMU] starting"
	@qemu-system-x86_64 $(QEMU_FLAGS) -S 0<&0 & qemu=$$!; \
	trap 'kill $$qemu 2>/dev/null || true' INT TERM HUP; \
	until ss -Htln "sport = :$(GDB_PORT)" | grep -q .; do \
		kill -0 $$qemu 2>/dev/null || { echo "[QEMU] exited before gdbstub came up" >&2; exit 1; }; \
		sleep 0.05; \
	done; \
	echo "[QEMU] wfd"; \
	wait $$qemu

$(LIMINE_DIR)/limine:
	@mkdir -p $(DEPS_ROOT)
	@if [ ! -d "$(LIMINE_DIR)" ]; then \
		git clone --depth=1 --branch=$(LIMINE_BRANCH) https://github.com/limine-bootloader/limine.git "$(LIMINE_DIR)"; \
	fi
	@$(MAKE) -C "$(LIMINE_DIR)"

clean:
	@$(MAKE) -C $(ABS_ROOT)/kernel clean
	@rm -rf $(WORK_ROOT)/qemu.log $(WORK_ROOT)/serial.log
	@rm -rf $(DISK_IMAGE)

.PHONY: all run debug kernel clean
