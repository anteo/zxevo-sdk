# Translate EXX to z88dk assembly in the archive's own build directory.
ZX_COMMON_EXX_RULES := $(lastword $(MAKEFILE_LIST))
ZX_SDK_ROOT := $(abspath $(ZX_COMMON_ROOT)/../..)
ZX_EXX_MK := $(ZX_SDK_ROOT)/upstream/exx/exx.mk

ifneq ($(wildcard $(ZX_EXX_MK)),)
include $(ZX_EXX_MK)
else
# A direct library build can initialize EXX when it first needs an EXX source.
$(ZX_EXX_MK):
ifeq ($(SKIP_SUBMODULES),1)
	@printf '%s\n' 'EXX submodule is missing. Run make submodules from the SDK root.' >&2; exit 1
else
	$(MAKE) -C "$(ZX_SDK_ROOT)" exx-submodule
endif
exx_compile = $(MAKE) "$@" SKIP_SUBMODULES=1
endif

EXX_TARGET := z80asm
EXX_FLAGS += --section code_clib

COMMON_EXX := $(sort $(wildcard ../common/src/*/z80/*.exx))
COMMON_EXX_ASM := $(patsubst ../common/src/%.exx,$(BUILD)/common/%.asm,$(COMMON_EXX))
COMMON_EXX_OBJECTS := $(COMMON_EXX_ASM:.asm=.o)
COMMON_OBJECTS += $(COMMON_EXX_OBJECTS)

ifneq ($(COMMON_EXX_ASM),)
$(COMMON_EXX_ASM): $(BUILD)/common/%.asm: ../common/src/%.exx $(ZX_COMMON_EXX_RULES) $(ZX_EXX_MK) $(EXX_TOOL_DEPS)
	$(exx_compile)

$(COMMON_EXX_OBJECTS): $(BUILD)/common/%.o: $(BUILD)/common/%.asm Makefile $(COMMON_ASM_HEADERS)
	$(Z80ASM) -mz80 -I$(COMMON_ASM_INCLUDE) -o=$@ $<
endif

ifneq ($(EXX_SOURCES),)
EXX_ASM := $(patsubst src/%.exx,$(BUILD)/exx/%.asm,$(EXX_SOURCES))
$(EXX_ASM): $(BUILD)/exx/%.asm: src/%.exx $(ZX_COMMON_EXX_RULES) $(ZX_EXX_MK) $(EXX_TOOL_DEPS)
	$(exx_compile)
endif

$(eval $(call exx_include_dependencies,$(COMMON_EXX_ASM) $(EXX_ASM)))
