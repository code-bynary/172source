IOPATH=/root/iolib
BASEPATH=/root/cgame

INC=-I$(BASEPATH)/include -I$(BASEPATH) -I$(IOPATH)/inc -I$(BASEPATH)/libcm -I$(BASEPATH)/lua/src -I$(BASEPATH)/lua/LuaBridge -I$(BASEPATH)/lua/LuaBridge/detail
IOLIB_OBJ=$(BASEPATH)/libgs/gs/*.o $(BASEPATH)/libgs/io/*.o $(BASEPATH)/libgs/db/*.o $(BASEPATH)/libgs/log/*.o 
CMLIB=$(BASEPATH)/libcm.a $(BASEPATH)/libonline.a $(IOLIB_OBJ) $(BASEPATH)/collision/libTrace.a $(BASEPATH)/liblua.a
DEF = -DLINUX -D_DEBUG  -D__THREAD_SPIN_LOCK__ -DUSE_LOGCLIENT
DEF += -D__USER__=\"$(USER)\"

THREAD = -D_REENTRANT -D_THREAD_SAFE -D_PTHREADS 
THREADLIB = -lpthread  
PCRELIB = -lpcre
ALLLIB = $(THREADLIB) $(PCRELIB) -lssl -lcrypto -lstdc++ -ldl

CSTD = -std=gnu18
STD = -w -std=gnu++23 
OPTIMIZE = -O0 -g -ggdb
CC=gcc $(CSTD) $(DEF) $(THREAD) $(OPTIMIZE)  
CPP=g++ $(STD) $(DEF) $(THREAD) $(OPTIMIZE) 
LD=g++ $(STD) -L/usr/local/ssl/lib $(OPTIMIZE) $(THREADLIB) 
AR=ar crs 
ARX=ar x

ifneq ($(wildcard .depend),)
include .depend
endif

ifeq ($(TERM),cygwin)
THREADLIB = -lpthread
CMLIB += /usr/lib/libgmon.a
DEF += -D__CYGWIN__
endif

dep:
	$(CC) -MM $(INC)  -c *.c* > .depend

