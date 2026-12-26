TITLE := RayCraft Manager
VERSION := 01.00
TITLE_ID := RAYCM0001
CONTENT_ID := IV0000-RAYCM0001_00-RAYCRAFTMGR00000
TOOLCHAIN := $(OO_PS4_TOOLCHAIN)
CC := clang
LD := ld.lld
PKG := $(TOOLCHAIN)/bin/linux
LIBS := -lc -lkernel -lc++ -lSceUserService -lSceVideoOut -lSceAudioOut -lScePad -lSceSysmodule -lSDL2
LIBMODULES := $(wildcard sce_module/*)
CFLAGS := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -O2 -c -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include
LDFLAGS := -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x --eh-frame-hdr -L$(TOOLCHAIN)/lib $(LIBS) $(TOOLCHAIN)/lib/crt1.o
all: $(CONTENT_ID).pkg
build/main.o: src/main.c ../shared/dashboard.h
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ $<
eboot.bin: build/main.o
	$(LD) build/main.o -o build/app.elf $(LDFLAGS)
	$(PKG)/create-fself -in=build/app.elf -out=build/app.oelf --eboot "eboot.bin" --paid 0x3800000000000011
sce_sys/param.sfo: Makefile
	$(PKG)/PkgTool.Core sfo_new $@
	$(PKG)/PkgTool.Core sfo_setentry $@ APP_TYPE --type Integer --maxsize 4 --value 1
	$(PKG)/PkgTool.Core sfo_setentry $@ APP_VER --type Utf8 --maxsize 8 --value '$(VERSION)'
	$(PKG)/PkgTool.Core sfo_setentry $@ ATTRIBUTE --type Integer --maxsize 4 --value 0
	$(PKG)/PkgTool.Core sfo_setentry $@ DOWNLOAD_DATA_SIZE --type Integer --maxsize 4 --value 0
	$(PKG)/PkgTool.Core sfo_setentry $@ SYSTEM_VER --type Integer --maxsize 4 --value 0
	$(PKG)/PkgTool.Core sfo_setentry $@ CATEGORY --type Utf8 --maxsize 4 --value 'gd'
	$(PKG)/PkgTool.Core sfo_setentry $@ CONTENT_ID --type Utf8 --maxsize 48 --value '$(CONTENT_ID)'
	$(PKG)/PkgTool.Core sfo_setentry $@ TITLE --type Utf8 --maxsize 128 --value '$(TITLE)'
	$(PKG)/PkgTool.Core sfo_setentry $@ TITLE_ID --type Utf8 --maxsize 12 --value '$(TITLE_ID)'
	$(PKG)/PkgTool.Core sfo_setentry $@ VERSION --type Utf8 --maxsize 8 --value '$(VERSION)'
pkg.gp4: eboot.bin sce_sys/param.sfo sce_sys/icon0.png sce_sys/about/right.sprx $(LIBMODULES)
	$(PKG)/create-gp4 -out $@ --content-id=$(CONTENT_ID) --files "$^"
$(CONTENT_ID).pkg: pkg.gp4
	$(PKG)/PkgTool.Core pkg_build $< .
	$(PKG)/PkgTool.Core pkg_validate --verbose $@
clean:
	rm -rf build eboot.bin pkg.gp4 sce_sys/param.sfo *.pkg
.PHONY: all clean