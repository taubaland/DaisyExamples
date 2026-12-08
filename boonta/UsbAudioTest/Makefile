# Project Name
TARGET = UsbAudioTest

CPP_SOURCES = UsbAudioTest.cpp

# USB audio API (UsbAudio_Read / UsbAudio_Write)
C_INCLUDES += -I../../libDaisy/Middlewares/Patched/ST/STM32_USB_Device_Library/Class/CDC/Inc

# Run from SRAM under the bootloader: `make sram` (see ../FLASHING.md, section 8).
APP_TYPE = BOOT_SRAM

# Library Locations
LIBDAISY_DIR = ../../libDaisy
DAISYSP_DIR = ../../DaisySP

SYSTEM_FILES_DIR = $(LIBDAISY_DIR)/core
include $(SYSTEM_FILES_DIR)/Makefile

SRAM_ENTRY = $(shell $(PREFIX)readelf -h $(BUILD_DIR)/$(TARGET).elf 2>/dev/null | awk '/Entry point/ {print $$NF}')

.PHONY: sram
sram: all
	@echo "loading $(BUILD_DIR)/$(TARGET).elf into SRAM, entry $(SRAM_ENTRY)"
	@$(OCD) -s $(OCD_DIR) $(OCDFLAGS) \
		-c "set APP_ELF $(BUILD_DIR)/$(TARGET).elf; \
		    set APP_ENTRY $(SRAM_ENTRY); \
		    unset -nocomplain _" \
		-f sram-load.cfg

# The bootloader, over the ST-Link, into internal flash.
.PHONY: boot
boot:
	$(OCD) -s $(OCD_DIR) $(OCDFLAGS) \
		-c "program $(BOOT_BIN) 0x08000000 verify reset exit"
