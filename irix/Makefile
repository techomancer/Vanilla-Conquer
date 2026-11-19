#!smake
# Vanilla Conquer for IRIX 6.5, SGI MIPSpro 7.4 (n32).
#
# Source lists come from upstream's CMakeLists via mkdef.py -> project.def ->
# gen.sh -> objs.mk. After pulling upstream, run on a Linux host:
#     python3 irix/mipspro_transform.py && python3 irix/mkdef.py && sh irix/gitinfo.sh
# then "cd irix && ./gen.sh" (bash) and build here with smake.

CC       = cc
CXX      = CC
LD       = CC
AR       = ar

DEBUG    = 0

CPPFLAGS  = -I. -I.. -I../common
CPPFLAGS += -I../../SDL/include
CPPFLAGS += -D__BIG_ENDIAN__=1
CPPFLAGS += -DTRUE_FALSE_DEFINED=1
CPPFLAGS += -DENGLISH=1
CPPFLAGS += -DSDL_BUILD=1 -DSDL2_BUILD=1 -DNEW_VIDEO_BUILD=1
CPPFLAGS += -DNETWORKING=1 -DWINSOCK_IPX=1
CPPFLAGS += -DFIXIT_FAST_LOAD=1
# Audio: OpenAL Soft 1.15.1 for IRIX (dmedia backend), ../../openal-soft/irix
CPPFLAGS += -DOPENAL_BUILD=1 -I../../openal-soft/include/AL

ABI_FLAGS = -mips3 -n32

#if $(DEBUG) == "1"
OPT_FLAGS = -g -DDEBUG -D_DEBUG
#else
OPT_FLAGS = -O2 -DNDEBUG
#endif

# -signed: plain char is signed, as on x86 (upstream uses -fsigned-char).
# C++11 keywords MIPSpro does not know. Everything else is handled in source.
CXX11_COMPAT = -Dconstexpr=const -D"static_assert(x,y)=" -Dnullptr=0 -Dnoexcept=

# 1001: newline at EOF; 3303: meaningless qualifier on return type;
# 3321: missing return type; 3970: pointer/int conversion; 3968: 64->32 bit
# conversion (SDL headers); 1110: unreachable statement; 1174/1552: unused
WOFF     = -woff 1001,1110,1174,1552,3303,3321,3968,3970

CFLAGS   = $(ABI_FLAGS) $(OPT_FLAGS) -signed -c99 $(WOFF)
CXXFLAGS = $(ABI_FLAGS) $(OPT_FLAGS) -signed -no_auto_include -c99 -D__c99 -LANG:exceptions=OFF -LANG:restrict=ON -LANG:vla=ON $(WOFF) $(CXX11_COMPAT)
LDFLAGS  = $(ABI_FLAGS)
LIBS     = ../../SDL/irix/libSDL2.a ../../openal-soft/irix/libOpenAL.a -lgen -lm -laudio -lexc -lpthread

default: all

include objs.mk

all: $(ALL_TARGETS)

clean:
	rm -f $(ALL_TARGETS)
	rm -rf objs

objs.mk: project.def gen.sh
	./gen.sh

.PHONY: all clean default
