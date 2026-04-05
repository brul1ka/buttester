ifeq ($(strip $(DEVKITARM)),)
$(error "Please set DEVKITARM in your environment")
endif

include $(DEVKITARM)/3ds_rules

# names and paths
TARGET      := $(notdir $(CURDIR))
BUILD       := build
SOURCES     := source
INCLUDES    := include
ASSETS      := assets
GRAPHICS    := gfx
ROMFS       := romfs
GFXBUILD    := $(ROMFS)/gfx

# app settings for smdh (icon and description)
APP_TITLE       := Buttester
APP_DESCRIPTION := Test app for 3DS
APP_AUTHOR      := brul1ka
ICON            := $(ASSETS)/icon.png

# compilation flags
ARCH    := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
CFLAGS  := -g -Wall -O2 -mword-relocations -ffunction-sections $(ARCH) -D__3DS__
CFLAGS  += $(foreach dir,$(INCLUDES),-I$(CURDIR)/$(dir)) -I$(CTRULIB)/include
CXXFLAGS := $(CFLAGS) -fno-rtti -fno-exceptions -std=gnu++11
LDFLAGS  := -specs=3dsx.specs -g $(ARCH) -L$(CTRULIB)/lib
LIBS     := -lcitro2d -lcitro3d -lctru -lm

# find sources and graphics
CFILES   := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
CPPFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.cpp)))
GFXFILES := $(foreach dir,$(GRAPHICS),$(notdir $(wildcard $(dir)/*.t3s)))

# object files will be placed in build/
OFILES   := $(addprefix $(BUILD)/, $(CPPFILES:.cpp=.o) $(CFILES:.c=.o))
T3XFILES := $(addprefix $(GFXBUILD)/, $(GFXFILES:.t3s=.t3x))

# search paths for make
export VPATH := $(foreach dir,$(SOURCES),$(CURDIR)/$(dir)) $(foreach dir,$(GRAPHICS),$(CURDIR)/$(dir))

.PHONY: all clean

# main target
all: $(BUILD) $(GFXBUILD) $(T3XFILES) $(TARGET).smdh $(TARGET).elf $(TARGET).3dsx

$(BUILD):
	@mkdir -p $(BUILD)

$(GFXBUILD):
	@mkdir -p $(GFXBUILD)

# smdh generation (icon, title, author)
$(TARGET).smdh: $(ICON)
	@echo "Creating SMDH..."
	@smdhtool --create "$(APP_TITLE)" "$(APP_DESCRIPTION)" "$(APP_AUTHOR)" $(ICON) $@

# elf compilation
$(TARGET).elf: $(OFILES)
	@echo "Linking ELF..."
	@$(CXX) $(LDFLAGS) $(OFILES) $(LIBS) -o $@

# 3dsx assembly (for homebrew launcher)
$(TARGET).3dsx: $(TARGET).elf $(TARGET).smdh
	@echo "Creating 3DSX..."
	@3dsxtool $< $@ --romfs=$(ROMFS) --smdh=$(TARGET).smdh

# rule for graphics (tex3ds)
$(GFXBUILD)/%.t3x: %.t3s
	@echo "Converting graphic: $<"
	@tex3ds -i $< -o $@

# rules for object files (output to build folder)
$(BUILD)/%.o: %.cpp
	@echo "Compiling: $<"
	@$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/%.o: %.c
	@echo "Compiling: $<"
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@echo "Cleaning..."
	@rm -rf $(BUILD) *.elf *.3dsx *.smdh