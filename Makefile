# Bauen / build:  make        (braucht devkitPro mit switch-dev / needs devkitPro with switch-dev)
.SUFFIXES:
ifeq ($(strip $(DEVKITPRO)),)
$(error "DEVKITPRO fehlt / is not set. export DEVKITPRO=<path to>/devkitpro")
endif
TOPDIR ?= $(CURDIR)
include $(DEVKITPRO)/libnx/switch_rules

TARGET      := UpdateHinweisWeg
BUILD       := build
SOURCES     := source
APP_TITLE   := Update-Hinweis weg
APP_AUTHOR  := UpdateHinweisWeg
APP_VERSION := 2.0.0
ICON        := icon.jpg

ARCH     := -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE
CFLAGS   := -g -Wall -Wextra -Wno-unused-function -O2 -ffunction-sections -fdata-sections $(ARCH) \
            -D__SWITCH__ -DNDEBUG -I$(TOPDIR)/source -isystem $(TOPDIR)/third_party -I$(LIBNX)/include
ASFLAGS  := -g $(ARCH) -I$(TOPDIR)/assets
LDFLAGS  := -specs=$(DEVKITPRO)/libnx/switch.specs -g $(ARCH) -Wl,-Map,$(notdir $*.map)
LIBS     := -lnx -lm
LIBPATHS := -L$(LIBNX)/lib

ifneq ($(BUILD),$(notdir $(CURDIR)))
export OUTPUT  := $(CURDIR)/$(TARGET)
export TOPDIR  := $(CURDIR)
export VPATH   := $(CURDIR)/source
export DEPSDIR := $(CURDIR)/$(BUILD)
export LD      := $(CC)
export OFILES  := $(patsubst source/%.c,%.o,$(wildcard source/*.c)) assets.o
export APP_ICON := $(TOPDIR)/$(ICON)
export NROFLAGS := --icon=$(TOPDIR)/$(ICON) --nacp=$(CURDIR)/$(TARGET).nacp
.PHONY: all clean test
all: ; @mkdir -p $(BUILD) && $(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile
clean: ; @rm -rf $(BUILD) $(TARGET).nro $(TARGET).nacp $(TARGET).elf
test: ; @$(MAKE) --no-print-directory -C tests
else
.PHONY: all
all: $(OUTPUT).nro
$(OUTPUT).nro: $(OUTPUT).elf $(OUTPUT).nacp $(APP_ICON)
$(OUTPUT).elf: $(OFILES)
-include $(OFILES:.o=.d)
endif
