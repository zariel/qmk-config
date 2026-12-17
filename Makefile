include qmk.mk

QMK_HOME ?= $(CURDIR)/qmk_firmware
JOBS ?= 4
CORNE_KEYMAP := keyboards/mechboards/crkbd/r2g/6col/keymaps/chris
export QMK_HOME

# Source archives contain the complete tree without Git metadata.
ifeq ($(wildcard $(QMK_HOME)/.git),)
export SKIP_GIT := yes
endif

.PHONY: all setup prepare build package render flash
all: build

setup:
	@if [ ! -d "$(QMK_HOME)" ]; then \
		git clone --no-checkout --depth 1 https://github.com/qmk/qmk_firmware.git "$(QMK_HOME)"; \
	fi
	git -C "$(QMK_HOME)" fetch --depth 1 origin tag "$(QMK_VERSION)"
	@test "$$(git -C "$(QMK_HOME)" rev-parse "$(QMK_VERSION)^{commit}")" = "$(QMK_REVISION)" || \
		{ echo 'QMK tag does not match the pinned commit in qmk.mk.' >&2; exit 1; }
	git -C "$(QMK_HOME)" checkout --detach "$(QMK_REVISION)"
	git -C "$(QMK_HOME)" submodule update --init --recursive --depth 1

prepare:
	@test -f "$(QMK_HOME)/Makefile" || { echo 'Run make setup first.' >&2; exit 1; }
	@if [ -e "$(QMK_HOME)/.git" ]; then \
		test "$$(git -C "$(QMK_HOME)" rev-parse HEAD)" = "$(QMK_REVISION)" || \
		{ echo 'QMK revision differs from qmk.mk; run make setup.' >&2; exit 1; }; \
	fi
	# QMK discovers board definitions in its firmware tree, outside userspace.
	# The vendored R2G subtree owns this path, including removal of obsolete files.
	rm -rf "$(QMK_HOME)/keyboards/mechboards/crkbd/r2g"
	cp -R vendor/mechboards/keyboards/. "$(QMK_HOME)/keyboards/"
	mkdir -p "$(QMK_HOME)/keyboards/mechboards/crkbd/r2g/qp_font"
	cp vendor/jetbrains-mono/generated/*.qff.[ch] "$(QMK_HOME)/keyboards/mechboards/crkbd/r2g/qp_font/"

build: prepare
	qmk userspace-compile -j $(JOBS) -p

render: prepare
	mkdir -p .build/render
	# Preserve language aliases for diagram labels; the firmware build expands them.
	qmk c2json --no-cpp -kb mechboards/crkbd/r2g/6col -km chris -o .build/render/keymap.json $(CORNE_KEYMAP)/keymap.c
	qmk info -kb mechboards/crkbd/r2g/6col -f json > .build/render/info.json
	keymap -c $(CORNE_KEYMAP)/render.yaml parse -q .build/render/keymap.json -l BASE GAME NAV NUM SYM FN SYSTEM -o .build/render/keymap.yaml
	keymap -c $(CORNE_KEYMAP)/render.yaml draw -j .build/render/info.json -l LAYOUT_split_3x6_3 -o $(CORNE_KEYMAP)/layers.svg .build/render/keymap.yaml

# Backs up both halves before overwriting either; see scripts/flash.py.
flash: build
	python3 scripts/flash.py mechboards_crkbd_r2g_6col_chris.uf2

package: build
	python3 scripts/package.py
