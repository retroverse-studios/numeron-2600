# NUMERON for the Atari 2600. `make` builds the cartridge; `make test` checks
# it. The framework is the lab kit, copied into kit/: see kit/KIT.md.

NAME     := numeron
KIT      := kit
ROM      := build/$(NAME).bin
GEN      := build/gen
DASM_INC := $(shell dirname $$(dirname $$(readlink -f $$(which dasm))))/machines/atari2600
PY       := python3
SRC      := $(wildcard src/*.asm src/*.inc $(KIT)/src/*.inc)

all: $(ROM)

$(GEN)/font.inc: tools/font.py $(KIT)/tools/make_font.py
	@mkdir -p $(GEN)
	$(PY) tools/font.py $@
$(GEN)/pics.inc: tools/data.py tools/font.py tools/fortune.py tools/dry.py tools/title.py tools/pairs.py tools/names.py tools/model.py
	@mkdir -p $(GEN)
	$(PY) tools/data.py $(GEN)

$(ROM): $(SRC) $(GEN)/font.inc $(GEN)/pics.inc
	dasm src/main.asm -Isrc -I$(KIT)/src -I$(GEN) -I$(DASM_INC) -f3 -v0 -o$@ -lbuild/$(NAME).lst -sbuild/$(NAME).sym
	@size=$$(wc -c < $@); if [ $$size -ne 32768 ]; then echo "FAIL: ROM is $$size bytes, not 32768"; exit 1; fi

test: $(ROM)
	$(PY) $(KIT)/tools/vendor.py --check .
	$(PY) tests/test_game.py

# The rules against the NUMERON app's own code, every day from 1900 to 2099.
# Needs Node, and the app's repository beside this one.
test-app:
	node tests/test_app.mjs

# The box, labels, ROM and document pages of the web page, in site/. Needs
# Pillow, pandoc, Chrome, and the studio's landing-kit beside this folder.
site: $(ROM)
	cp $(ROM) site/$(NAME).bin
	$(PY) tools/compose_print.py site/print
	node ../landing-kit/pages.mjs
	node ../landing-kit/pages.mjs check

.PHONY: all test test-app site
.DELETE_ON_ERROR:
