#---------------------------------------------------------------------------------
# Clear the implicit built in rules
#---------------------------------------------------------------------------------
.SUFFIXES:
#---------------------------------------------------------------------------------
ifeq ($(strip $(DEVKITARM)),)
$(error "Please set DEVKITARM in your environment. export DEVKITARM=<path to>devkitARM)
endif

include $(DEVKITARM)/gba_rules

#---------------------------------------------------------------------------------
# TARGET is the name of the output, if this ends with _mb a multiboot image is generated
# BUILD is the directory where object files & intermediate files will be placed
# SOURCES is a list of directories containing source code
# DATA is a list of directories containing data files
# INCLUDES is a list of directories containing header files
#---------------------------------------------------------------------------------
TARGET		:=	$(shell basename $(CURDIR))
BUILD		:=	build
SOURCES		:=	src
DATA		:=	data
INCLUDES	:=	inc -Igfx -Iaudio
GRAPHICS	:=	gfx
AUDIO	    :=  audio

LIBTONC		:=	$(DEVKITPRO)/libtonc

#---------------------------------------------------------------------------------
# grit settings
#---------------------------------------------------------------------------------
GRIT		:=	$(DEVKITPRO)/tools/bin/grit

#---------------------------------------------------------------------------------
# mmutil / maxmod settings
#---------------------------------------------------------------------------------
MMUTIL		:=	$(DEVKITPRO)/tools/bin/mmutil

#---------------------------------------------------------------------------------
# Explicit tool paths (for Windows / MSYS / PowerShell safety)
#---------------------------------------------------------------------------------
GBAFIX		:=	$(DEVKITPRO)/tools/bin/gbafix
export GBAFIX

#---------------------------------------------------------------------------------
# options for code generation
#---------------------------------------------------------------------------------
ARCH	:=	-mthumb -mthumb-interwork

CFLAGS	:=	-Wall -O3 \
			-mcpu=arm7tdmi -mtune=arm7tdmi \
 			-fomit-frame-pointer \
			-ffast-math \
			$(ARCH)
# ※ CFLAGS は、debug: 使用の際は '-g -O0' に変更される

CFLAGS		+=	$(INCLUDE)
#CFLAGS  	+= -I$(LIBTONC)/include
CXXFLAGS	:=	$(CFLAGS) -fno-rtti -fno-exceptions -fcoroutines

ASFLAGS		:=	$(ARCH)
LDFLAGS		=	-g $(ARCH) -Wl,-Map,$(notdir $@).map
#LDFLAGS   	+=	-L$(LIBTONC)/lib -ltonc

#---------------------------------------------------------------------------------
# path to tools - this can be deleted if you set the path to the toolchain in windows
#---------------------------------------------------------------------------------
export PATH		:=	$(DEVKITARM)/bin:$(PATH) \
					$(DEVKITPRO)/tools/bin

#---------------------------------------------------------------------------------
# any extra libraries we wish to link with the project
#---------------------------------------------------------------------------------
LIBS	:=	-lmm -lgba

#---------------------------------------------------------------------------------
# list of directories containing libraries, this must be the top level containing
# include and lib
#---------------------------------------------------------------------------------
LIBDIRS	:=	$(LIBGBA)

#---------------------------------------------------------------------------------
# no real need to edit anything past this point unless you need to add additional
# rules for different file extensions
#---------------------------------------------------------------------------------
ifneq ($(BUILD),$(notdir $(CURDIR)))
#---------------------------------------------------------------------------------

export OUTPUT	:=	$(CURDIR)/$(BUILD)/$(TARGET)
export VPATH	:=	$(foreach dir,$(SOURCES),$(CURDIR)/$(dir)) \
					$(foreach dir,$(DATA),$(CURDIR)/$(dir)) \
					$(foreach dir,$(GRAPHICS),$(CURDIR)/$(dir)) \


export DEPSDIR	:=	$(CURDIR)/$(BUILD)

#---------------------------------------------------------------------------------
# automatically build a list of object files for our project
#---------------------------------------------------------------------------------
BINFILES	:=	$(foreach dir,$(DATA),$(notdir $(wildcard $(dir)/*.*)))

CFILES		:=	$(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
CPPFILES	:=	$(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.cpp)))
SFILES		:=	$(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.s)))

GFXFILES	:=	$(foreach dir,$(GRAPHICS),$(notdir $(wildcard $(dir)/*.png)))
#
#PNG_16		:=	$(foreach dir,$(GRAPHICS),$(notdir $(filter %_16.png,$(wildcard $(dir)/*.png))))
#PNG_FONT	:=	$(foreach dir,$(GRAPHICS),$(notdir $(filter %_font.png,$(wildcard $(dir)/*.png))))
#PNG_NORMAL	:=	$(foreach dir,$(GRAPHICS),$(notdir $(filter-out %_16.png %_font.png,$(wildcard $(dir)/*.png))))
#
GFX_16_FILES := $(filter %_16.png,$(GFXFILES))
GFX_FOTNS	:=	$(GRAPHICS)/font08.png


# MaxMod音楽ファイルがある場合の処理
ifneq ($(strip $(AUDIO)),)
	export AUDIOFILES	:=	$(foreach dir,$(notdir $(wildcard $(AUDIO)/*.*)),$(CURDIR)/$(AUDIO)/$(dir))
	BINFILES += soundbank.bin
endif

#---------------------------------------------------------------------------------
# use CXX for linking C++ projects, CC for standard C
#---------------------------------------------------------------------------------
ifeq ($(strip $(CPPFILES)),)
#---------------------------------------------------------------------------------
	export LD	:=	$(CC)
#---------------------------------------------------------------------------------
else
#---------------------------------------------------------------------------------
	export LD	:=	$(CXX)
#---------------------------------------------------------------------------------
endif
#---------------------------------------------------------------------------------

export OFILES	:=	$(addsuffix .o,$(BINFILES)) \
					$(GFXFILES:.png=.o) \
					$(CPPFILES:.cpp=.o) \
					$(CFILES:.c=.o) \
					$(SFILES:.s=.o)

#					$(PNG_16:.png=.o) \
#					$(PNG_FONT:.png=.o) \
#					$(PNG_NORMAL:.png=.o) \


#---------------------------------------------------------------------------------
# build a list of include paths
#---------------------------------------------------------------------------------
export INCLUDE	:=	$(foreach dir,$(INCLUDES),-I$(CURDIR)/$(dir)) \
					$(foreach dir,$(LIBDIRS),-I$(dir)/include) \
					-I$(CURDIR)/$(BUILD)

#---------------------------------------------------------------------------------
# build a list of library paths
#---------------------------------------------------------------------------------
export LIBPATHS	:=	$(foreach dir,$(LIBDIRS),-L$(dir)/lib)

.PHONY: $(BUILD) clean


#---------------------------------------------------------------------------------
$(BUILD):
	@[ -d $@ ] || mkdir -p $@
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile

#---------------------------------------------------------------------------------
all	: $(BUILD)

clean:
	@echo clean ...
	@rm -fr \
		$(BUILD) \
		$(TARGET).elf \
		$(TARGET).gba


#---------------------------------------------------------------------------------
# ================================================================================
# Debug build
# ================================================================================
DEBUG_FLAGS = -g -O0
debug: CFLAGS += $(DEBUG_FLAGS)
debug: CXXFLAGS += -g -O0
debug: LDFLAGS += -g
debug: all
-include $(DEPENDS)

else

DEPENDS	:=	$(OFILES:.o=.d)

#---------------------------------------------------------------------------------
# main targets
#---------------------------------------------------------------------------------
$(OUTPUT).gba	:	$(OUTPUT).elf

$(OUTPUT).elf	:	$(OFILES)

%.o	:	%.pcx
	@echo $(notdir $<)
	@$(bin2o)

#%.o	:	%.png

#---------------------------------------------------------------------------------
# rule for generating soundbank file from audio files
#---------------------------------------------------------------------------------
soundbank.bin soundbank.h:	$(AUDIOFILES)
#---------------------------------------------------------------------------------
	@mmutil $^ -osoundbank.bin -hsoundbank.h

#---------------------------------------------------------------------------------
%.bin.o	%_bin.h :	%.bin
#---------------------------------------------------------------------------------
	@echo $(notdir $<)
	@$(bin2o)

#---------------------------------------------------------------------------------
# With matching grit-file
%.s %.h	: %.png #%.grit
	@echo "grit 1"
	$(GRIT) $< -gt -gB4 -mRtpf -mLs $(<D)/$(notdir $(<D)).grit
#	$(GRIT) $< -gt -gB4 -m -ps 0 $(<D)/$(notdir $(<D)).grit
#	$(GRIT) $< -gt -gB4 -m -mR4 -p6

font_%.s font_%.h	: font_%.png
	@echo "grit 3"
	$(GRIT) $< -gt -gB4 -m -pn 16 -ps 0
#	$(GRIT) $< -gt -gB4 -m -mR4 -mB16 -pn 16 -ps 0
#	$(GRIT) $< -gt -gB4 -m -mR4 -ps 0
# 	$(GRIT) $< -gt -gB4 -m -mR4 -ps 16 $(<D)/$(notdir $(<D)).grit
# $*.grit

%_256.s %_256.h	: %_256.png
	@echo "grit 4"
	$(GRIT) $< -gt -gB8 -mR -m -p
#	$(GRIT) $< -gt -gB8 -fts -mR8 -mR! -m -p
#	$(GRIT) $< -gt -gB8 -m -mR8 -p
#	$(GRIT) $< -gt -gB8 -m -p $(<D)/$(notdir $(<D)).grit

obj_%.s obj_%.h	: obj_%.png
	@echo "grit 5"
	$(GRIT) $< -gt -gB4 -m! -p 

# No grit-file: try using dir.grit
%.s %.h	: %.png
	@echo "grit 2"
	$(GRIT) $< -gt -gB4 -m -mR4 -p $(<D)/$(notdir $(<D)).grit 



#---------------------------------------------------------------------------------
#font08.s font08.h	:	font08.png
#	$(GRIT) $< -gt -gu4 -gB4 -Mw1 -Mh1

#logo.s logo.h	:	logo.png
#	$(GRIT) $< -gt -gB4 -m -mR4 -p

#title.s title.h	:	title.png
#	$(GRIT) $< -gt -gB4 -m -mR4 -p

#$(PNG_16:.png=.s) $(PNG_16:.png=.h): %.s %.h: %.png
#	@echo "grit 1"
#	$(GRIT) $< -gt -gB4 -m -mR4 -p
#
#$(PNG_FONT:.png=.s)	$(PNG_FONT:.png=.h): %.s %.h: %.png
#	@echo "grit 2"
#	$(GRIT) $< -gt -gu4 -gB4 -Mw1 -Mh1
#
#$(PNG_NORMAL:.png=.s) $(PNG_NORMAL:.png=.h): %.s %.h: %.png
#	@echo "grit 3"
#	$(GRIT) $<


#---------------------------------------------------------------------------------
endif
#---------------------------------------------------------------------------------
