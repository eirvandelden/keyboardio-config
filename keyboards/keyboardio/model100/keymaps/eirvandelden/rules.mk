RGB_MATRIX_CUSTOM_USER = yes
SRC += tap_hold.c
SRC += macros.c

# A debug build that logs every key event to the QMK console for bin/typing-profile.
# Never the default: build it with `qmk compile ... -e TYPING_PROFILE=yes`.
TYPING_PROFILE ?= no
ifeq ($(strip $(TYPING_PROFILE)), yes)
  SRC += typing_profile.c
  OPT_DEFS += -DTYPING_PROFILE
endif
