PS5_PAYLOAD_SDK ?= /media/gringo/jogos/projetos/jb/tools/ps5-payload-sdk
include $(PS5_PAYLOAD_SDK)/toolchain/prospero.mk

CFLAGS := -Os -Wall -Werror -ffunction-sections -fdata-sections
LDFLAGS := -Wl,--gc-sections

all: elaborto-setup.elf

assets/kstuff.elf:
	mkdir -p assets
	cp ../payloads/kstuff.elf $@

assets/pldmgr.elf:
	mkdir -p assets
	cp ../payloads/pldmgr.elf $@

# Keep the SceNetCtl/SceUserService/SceSystemService libraries ahead of
# libSceAppInstUtil (and don't pass -lkernel): libSceAppInstUtil first makes
# the payload CRT fail before main() runs.
elaborto-setup.elf: main.c assets/kstuff.elf assets/pldmgr.elf assets/param.json assets/icon0.png
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ main.c -lSceNetCtl -lSceUserService -lSceSystemService -lSceAppInstUtil
	$(STRIP) $@

clean:
	rm -f elaborto-setup.elf assets/kstuff.elf assets/pldmgr.elf
