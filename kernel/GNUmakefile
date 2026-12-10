SHELL := /bin/bash
.SHELLFLAGS := -eu -o pipefail -c
.SUFFIXES:
.DELETE_ON_ERROR:
.DEFAULT_GOAL := all
MAKEFLAGS += --no-builtin-rules --no-builtin-variables

SELF_MAKEFILE	:= $(lastword $(MAKEFILE_LIST))
KERNEL_ROOT		:= $(realpath $(dir $(SELF_MAKEFILE)))

WORK_ROOT		?= $(abspath $(KERNEL_ROOT)/../build)
KERNEL_WORK		:= $(WORK_ROOT)/kernel
HEADER_GEN_ROOT	:= $(KERNEL_WORK)/include/generated

LATEST_TAG		:= $(shell git describe --tags --abbrev=0 2>/dev/null)
ifeq ($(VERSION),)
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
endif

VERSION_FILE	:= $(KERNEL_WORK)/version
VERSION_HEADER	:= $(HEADER_GEN_ROOT)/version.h

# Version file;
# If the version has changed (old version != temp version)
# update the $(VERSION_FILE), chaing the mtime and having
# make rebuild all recipes that have it as a dependency.
$(VERSION_FILE): force-version
	@mkdir -p $(dir $@)
	@printf '%s\n' "$(VERSION)" > $@.tmp

	@if ! cmp -s $@ $@.tmp; then \
		mv -f $@.tmp $@; \
	else \
		rm -f $@.tmp; \
	fi

$(VERSION_HEADER): $(VERSION_FILE)
	@mkdir -p $(dir $@)
	@printf "#ifndef _KERNEL_CONFIG\n#define _KERNEL_CONFIG\n\n#define KERNEL_VERSION \"%s\"\n\n#define KERNEL_BUILDID \"%s\"\n\n#endif /* _KERNEL_CONFIG */\n" \
		"$(VERSION)" "$(BUILD_ID)"> $@

# TODO support aarch64 & riscv64
ARCH		?= x86_64
ifeq ($(filter $(ARCH),x86_64),)
	$(error Invalid architecture $(ARCH), use one of the following; x86_64)
endif

SOURCE_ROOT	:= $(KERNEL_ROOT)/source
ARCH_ROOT	:= $(SOURCE_ROOT)/arch

ifeq ($(origin CXX), default)
	CXX := clang++
endif
ifeq ($(origin CXX), undefined)
	CXX := clang++
endif
LD			?= $(CXX)

CXXFLAGS	:=
LDFLAGS		:=
ASMFLAGS	:=

ifeq ($(BUILD_ID),release)
	CXXFLAGS	+= -O2 -g0
else
	CXXFLAGS	+= -gdwarf-4
endif

# TODO configurable scheduling policies
CXXFLAGS	+= -Wall -Wextra -Werror \
				-std=gnu++23 -pipe \
				-ffreestanding -fno-common \
				-fno-exceptions -fno-rtti \
				-fno-stack-check -fno-stack-protector \
				-ffunction-sections \
				-fdata-sections \
				-nostdinc \
				-isystem $(HEADER_GEN_ROOT) \
				-isystem $(SOURCE_ROOT) \
				-include__autoimport.hh \
				-D_x86_64=1 \
				-D_ARCH=_$(ARCH) \
				-D_SCHED_POLICY=1 \
				-MD -MP \
				-target $(ARCH)-unknown-none-elf

LDFLAGS		+= -nostdlib -static -Wl,-no-pie \
				-Wl,-T,$(KERNEL_ROOT)/link/$(ARCH).lds \
				-Wl,-z,max-page-size=0x1000 \
				-Wl,-z,noexecstack \
				-Wl,--gc-sections \
				-fuse-ld=lld \
				-Wl,--build-id=sha1

ASMFLAGS	+= -D__ASM__

# According to https://gcc.gnu.org/bugzilla/show_bug.cgi?id=70738
# since v7.0 -mgeneral-regs-only is supported on x86, we add the
# common SIMD/floating point extensions anyway to be safe.
ifeq ($(ARCH),x86_64)
	CXXFLAGS	+= -march=x86-64 \
					-mgeneral-regs-only \
					-mno-mmx -mno-sse -mno-sse2 \
					-mno-avx -mno-x87 \
					-mno-red-zone -mcmodel=kernel
	LDFLAGS		+= -Wl,-m,elf_x86_64
endif

# Ensure the source files are sorted for reproducibility.
SOURCE_FILES	:= $(shell find -L $(SOURCE_ROOT) -type f ! -path '$(ARCH_ROOT)/*' 2>/dev/null | LC_ALL=C sort)
SOURCE_FILES	+= $(shell find -L $(ARCH_ROOT)/$(ARCH) -type f 2>/dev/null | LC_ALL=C sort)

CXXSOURCES		:= $(filter %.cc,$(SOURCE_FILES))
ASMSOURCES		:= $(filter %.S,$(SOURCE_FILES))

OBJECT_FILES	:= $(addprefix $(KERNEL_WORK)/obj-$(ARCH)/,$(CXXSOURCES:.cc=.cc.o) $(ASMSOURCES:.S=.S.o))
DEPS			:= $(addprefix $(KERNEL_WORK)/obj-$(ARCH)/,$(CXXSOURCES:.cc=.cc.d) $(ASMSOURCES:.S=.S.d))

all: $(KERNEL_WORK)/vmpmk

-include $(DEPS)

$(KERNEL_WORK)/vmpmk: GNUmakefile $(KERNEL_ROOT)/link/$(ARCH).lds $(OBJECT_FILES)
	@mkdir -p "$(dir $@)"
	@echo "[LD]  $@"
	@$(CXX) $(CXXFLAGS) $(LDFLAGS) $(OBJECT_FILES) -o $@

$(KERNEL_WORK)/obj-$(ARCH)/%.cc.o: %.cc GNUmakefile | $(VERSION_HEADER)
	@mkdir -p "$(dir $@)"
	@echo "[CXX] $<"
	@$(CXX) $(CXXFLAGS) -c $< -o $@

$(KERNEL_WORK)/obj-$(ARCH)/%.S.o: %.S GNUmakefile | $(VERSION_HEADER)
	@mkdir -p "$(dir $@)"
	@echo "[ASM] $<"
	@$(CXX) $(CXXFLAGS) $(ASMFLAGS) -x assembler-with-cpp -c $< -o $@

clean:
	@rm -rf $(KERNEL_WORK)/obj-$(ARCH) $(HEADER_GEN_ROOT)

.PHONY: all clean force-version
