VIA_ENABLE = yes
VIAL_ENABLE = yes
VIAL_INSECURE = yes

SRC += quantizer_mouse.c


GIT_DESCRIBE := $(shell git describe --tags --long --dirty="\\*" 2>/dev/null)
CFLAGS += -DGIT_DESCRIBE=$(GIT_DESCRIBE)
