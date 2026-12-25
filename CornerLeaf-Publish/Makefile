APP := build/WinterNotes.app
BIN := $(APP)/Contents/MacOS/CornerLeaf
CFLAGS := -fobjc-arc -O2 -mmacosx-version-min=13.0 -framework Cocoa
.PHONY: all run test install clean
all: $(BIN)

$(BIN): CornerLeaf.m $(wildcard *.inc) Info.plist Makefile
	mkdir -p $(dir $@)
	cp Info.plist $(APP)/Contents/
	xcrun clang $(CFLAGS) CornerLeaf.m -o "$@"
	codesign --force --sign - $(APP)

run: all
	open $(APP)

install: all
	mkdir -p "$$HOME/Applications"
	ditto $(APP) "$$HOME/Applications/WinterNotes.app"

test: all
	@d=$$(mktemp -d) && $(BIN) --test "$$d" && echo "测试通过 · 临时数据 $$d"

clean:
	rm -rf build/WinterNotes.app
