# Laeuft am PC / runs on a PC:  make -C tests
.PHONY: all core preview
all: core
core: ; gcc -Wall -Wextra -Werror -o /tmp/uhw_core test_core.c && /tmp/uhw_core
preview: ; cd .. && mkdir -p tests/out && gcc -O2 -Isource -isystem third_party -w tests/preview.c source/gfx.c source/ui.c -lm -o /tmp/uhw_preview && /tmp/uhw_preview tests/out
