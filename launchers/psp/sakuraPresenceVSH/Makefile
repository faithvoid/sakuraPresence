TARGET = sakuraPresenceVSH
OBJS = sakuraPresenceVSH.o

PSP_FW_VERSION = 371

CFLAGS  = -O2 -G0 -Wall
LDFLAGS =

LIBS = -lpspnet_apctl -lpspnet_inet -lpspnet -lpsputility -lpspdebug -lpspdisplay -lpspge -lpspctrl -lc

PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build_prx.mak
