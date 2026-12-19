# Builds never flash a connected board.
.DEFAULT_GOAL := build
DEVICE ?= ch32v002f4p6
MODE ?= sdi
PREFIX ?= riscv64-unknown-elf
DEVICES := ch32v002f4p6 ch32v002j4m6 ch32v006k8u7 ch32v006f8p7
MODES := sdi uart
ifeq ($(filter $(DEVICE),$(DEVICES)),)
$(error Unsupported DEVICE=$(DEVICE))
endif
ifeq ($(filter $(MODE),$(MODES)),)
$(error Unsupported MODE=$(MODE))
endif
PART_ch32v002f4p6 := CH32V002F4P6
PART_ch32v002j4m6 := CH32V002J4M6
PART_ch32v006k8u7 := CH32V006K8U7
PART_ch32v006f8p7 := CH32V006F8P7
FAMILY := $(if $(filter ch32v002%,$(DEVICE)),CH32V002,CH32V006)
LD := vendor/ch32fun/$(shell echo $(FAMILY) | tr A-Z a-z).ld
OUT := build/$(DEVICE)-$(MODE)
NEWLIB ?= /usr/include/newlib
ARCH ?= rv32ec_zmmul
CFLAGS := -march=$(ARCH) -mabi=ilp32e -Os -g -flto -ffunction-sections -fdata-sections \
          -msmall-data-limit=8 -fno-tree-loop-distribute-patterns -nostdlib \
          -I. -Ivendor/ch32fun -I$(NEWLIB) -Wall -Wextra -Wno-unused-parameter \
          -DCH32V00x=1 -D$(FAMILY)=1 -DDEVICE_$(PART_$(DEVICE))=1 \
          -DPIN_CHECK_UART=$(if $(filter uart,$(MODE)),1,0)
.PHONY: build all release clean
build: $(OUT)/firmware.bin $(OUT)/firmware.hex
$(OUT)/firmware.elf: main.c devices.h funconfig.h $(wildcard vendor/ch32fun/*.h) vendor/ch32fun/ch32fun.c $(LD) Makefile
	mkdir -p $(OUT)
	$(PREFIX)-gcc $(CFLAGS) main.c vendor/ch32fun/ch32fun.c -o $@ \
	  -T$(LD) -Wl,--gc-sections,-Map=$(OUT)/firmware.map,--print-memory-usage -lgcc
	$(PREFIX)-size $@
$(OUT)/firmware.bin: $(OUT)/firmware.elf
	$(PREFIX)-objcopy -O binary $< $@
$(OUT)/firmware.hex: $(OUT)/firmware.elf
	$(PREFIX)-objcopy -O ihex $< $@
all:
	@set -e; for device in $(DEVICES); do for mode in $(MODES); do \
	  $(MAKE) build DEVICE=$$device MODE=$$mode; done; done
release: all
	@set -e; for device in $(DEVICES); do for mode in $(MODES); do \
	  cp build/$$device-$$mode/firmware.bin ../release/$$device-$$mode.bin; \
	  cp build/$$device-$$mode/firmware.hex ../release/$$device-$$mode.hex; \
	done; done
clean:
	rm -rf build

.PHONY: test
test:
	python3 tools/test_host.py
