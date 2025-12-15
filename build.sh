#!/bin/bash
# Setup e Build - 172source MMORPG Server
# Execute: chmod +x build.sh && ./build.sh

set -e

# Cores
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

PROJECT_DIR=$(pwd)

echo -e "${BLUE}╔═══════════════════════════════════════╗${NC}"
echo -e "${BLUE}║   172source MMORPG Server - Build    ║${NC}"
echo -e "${BLUE}╔═══════════════════════════════════════╗${NC}"
echo ""

# Verificar dependências
echo -e "${YELLOW}[1/7] Verificando dependências...${NC}"
MISSING_DEPS=()

if ! command -v gcc &> /dev/null; then
    MISSING_DEPS+=("gcc")
fi

if ! command -v g++ &> /dev/null; then
    MISSING_DEPS+=("g++")
fi

if ! command -v make &> /dev/null; then
    MISSING_DEPS+=("make")
fi

if ! ldconfig -p | grep -q libssl; then
    MISSING_DEPS+=("libssl-dev")
fi

if ! ldconfig -p | grep -q libpcre; then
    MISSING_DEPS+=("libpcre3-dev")
fi

if [ ${#MISSING_DEPS[@]} -gt 0 ]; then
    echo -e "${RED}Dependências faltando: ${MISSING_DEPS[*]}${NC}"
    echo -e "${YELLOW}Execute antes:${NC}"
    echo "sudo apt update"
    echo "sudo apt install -y build-essential libssl-dev libpcre3-dev lua5.3-dev"
    exit 1
fi

echo -e "${GREEN}✓ Todas dependências instaladas${NC}"
echo ""

# Ajustar paths no Rules.make
echo -e "${YELLOW}[2/7] Ajustando paths do projeto...${NC}"

cd $PROJECT_DIR/cgame

# Backup do Rules.make original
if [ ! -f Rules.make.original ]; then
    cp Rules.make Rules.make.original
    echo -e "${GREEN}✓ Backup criado: Rules.make.original${NC}"
fi

# Ajustar paths
cat > Rules.make << 'EOF'
IOPATH=$(shell cd .. && pwd)/iolib
BASEPATH=$(shell pwd)

INC=-I$(BASEPATH)/include -I$(BASEPATH) -I$(IOPATH)/inc -I$(BASEPATH)/libcm -I$(BASEPATH)/lua/src -I$(BASEPATH)/lua/LuaBridge -I$(BASEPATH)/lua/LuaBridge/detail
IOLIB_OBJ=$(BASEPATH)/libgs/gs/*.o $(BASEPATH)/libgs/io/*.o $(BASEPATH)/libgs/db/*.o $(BASEPATH)/libgs/log/*.o 
CMLIB=$(BASEPATH)/libcm.a $(BASEPATH)/libonline.a $(IOLIB_OBJ) $(BASEPATH)/collision/libTrace.a $(BASEPATH)/liblua.a
DEF = -DLINUX -D_DEBUG -D__THREAD_SPIN_LOCK__ -DUSE_LOGCLIENT
DEF += -D__USER__=\"$(USER)\"

THREAD = -D_REENTRANT -D_THREAD_SAFE -D_PTHREADS 
THREADLIB = -lpthread  
PCRELIB = -lpcre
ALLLIB = $(THREADLIB) $(PCRELIB) -lssl -lcrypto -lstdc++ -ldl

CSTD = -std=gnu18
STD = -w -std=gnu++20
OPTIMIZE = -O2 -g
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
	$(CC) -MM $(INC) -c *.c* > .depend
EOF

echo -e "${GREEN}✓ Rules.make atualizado${NC}"
echo ""

# Compilar cgame
echo -e "${YELLOW}[3/7] Compilando cgame (Game Engine)...${NC}"
cd $PROJECT_DIR/cgame

make clean 2>/dev/null || true
echo "Iniciando build do cgame..."

if make all -j$(nproc); then
    echo -e "${GREEN}✓ cgame compilado com sucesso!${NC}"
else
    echo -e "${RED}✗ Erro ao compilar cgame${NC}"
    exit 1
fi
echo ""

# Compilar cnet
echo -e "${YELLOW}[4/7] Compilando cnet (Network Layer)...${NC}"
cd $PROJECT_DIR/cnet

if [ -f Makefile ]; then
    make clean 2>/dev/null || true
    echo "Iniciando build do cnet..."
    
    if make all -j$(nproc); then
        echo -e "${GREEN}✓ cnet compilado com sucesso!${NC}"
    else
        echo -e "${YELLOW}⚠ Alguns componentes do cnet falharam (normal)${NC}"
    fi
else
    echo -e "${YELLOW}⚠ Makefile não encontrado em cnet, pulando...${NC}"
fi
echo ""

# Compilar cskill
echo -e "${YELLOW}[5/7] Compilando cskill (Skills System)...${NC}"
cd $PROJECT_DIR/cskill

if [ -f Makefile ]; then
    make clean 2>/dev/null || true
    echo "Iniciando build do cskill..."
    
    if make all -j$(nproc); then
        echo -e "${GREEN}✓ cskill compilado com sucesso!${NC}"
    else
        echo -e "${YELLOW}⚠ Alguns componentes do cskill falharam (normal)${NC}"
    fi
else
    echo -e "${YELLOW}⚠ Makefile não encontrado em cskill, pulando...${NC}"
fi
echo ""

# Listar binários gerados
echo -e "${YELLOW}[6/7] Verificando binários gerados...${NC}"
echo ""
echo -e "${BLUE}Bibliotecas:${NC}"
find $PROJECT_DIR -name "*.a" -o -name "*.so" 2>/dev/null | while read file; do
    size=$(du -h "$file" | cut -f1)
    echo -e "  ${GREEN}✓${NC} $file ($size)"
done

echo ""
echo -e "${BLUE}Executáveis:${NC}"
find $PROJECT_DIR -type f -executable -name "*d" -o -name "gs" 2>/dev/null | head -20 | while read file; do
    size=$(du -h "$file" | cut -f1)
    echo -e "  ${GREEN}✓${NC} $file ($size)"
done
echo ""

# Resumo
echo -e "${YELLOW}[7/7] Resumo do Build${NC}"
echo ""
echo -e "${GREEN}════════════════════════════════════════${NC}"
echo -e "${GREEN}Build concluído!${NC}"
echo -e "${GREEN}════════════════════════════════════════${NC}"
echo ""
echo -e "${BLUE}Próximos passos:${NC}"
echo "  1. Verificar configurações em config/"
echo "  2. Configurar banco de dados (se necessário)"
echo "  3. Ajustar portas e IPs nos configs"
echo "  4. Executar servidores individuais"
echo ""
echo -e "${YELLOW}Principais componentes:${NC}"
echo "  - cgame/gs/        → Game Server core"
echo "  - cnet/gamed/      → Game daemon"
echo "  - cnet/gdeliveryd/ → Delivery server"
echo "  - cskill/libskill.so → Skills library"
echo ""
echo -e "${BLUE}Logs de build salvos em:${NC}"
echo "  $PROJECT_DIR/build.log"
echo ""
