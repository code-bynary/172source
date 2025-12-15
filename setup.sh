#!/bin/bash
# Setup de Dependências - 172source MMORPG Server
# Execute PRIMEIRO: chmod +x setup.sh && sudo ./setup.sh

set -e

GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

echo -e "${BLUE}════════════════════════════════════════${NC}"
echo -e "${BLUE}  172source - Instalação de Dependências${NC}"
echo -e "${BLUE}════════════════════════════════════════${NC}"
echo ""

# Detectar distribuição
if [ -f /etc/os-release ]; then
    . /etc/os-release
    OS=$ID
else
    echo "Não foi possível detectar a distribuição"
    exit 1
fi

echo -e "${YELLOW}Sistema detectado: $PRETTY_NAME${NC}"
echo ""

# Instalar dependências baseado na distro
case $OS in
    ubuntu|debian)
        echo -e "${YELLOW}Atualizando repositórios...${NC}"
        apt update
        
        echo -e "${YELLOW}Instalando dependências...${NC}"
        apt install -y \
            build-essential \
            gcc \
            g++ \
            make \
            libssl-dev \
            libpcre3-dev \
            lua5.3 \
            liblua5.3-dev \
            git \
            wget \
            curl
        ;;
        
    centos|rhel|fedora)
        echo -e "${YELLOW}Instalando dependências...${NC}"
        yum groupinstall -y "Development Tools"
        yum install -y \
            gcc \
            gcc-c++ \
            make \
            openssl-devel \
            pcre-devel \
            lua-devel \
            git \
            wget \
            curl
        ;;
        
    arch)
        echo -e "${YELLOW}Instalando dependências...${NC}"
        pacman -Sy --noconfirm \
            base-devel \
            gcc \
            make \
            openssl \
            pcre \
            lua \
            git \
            wget \
            curl
        ;;
        
    *)
        echo "Distribuição não suportada automaticamente: $OS"
        echo "Instale manualmente:"
        echo "  - build-essential (gcc, g++, make)"
        echo "  - libssl-dev"
        echo "  - libpcre3-dev"
        echo "  - lua5.3-dev"
        exit 1
        ;;
esac

echo ""
echo -e "${GREEN}✓ Todas dependências instaladas!${NC}"
echo ""
echo -e "${BLUE}Versões instaladas:${NC}"
gcc --version | head -1
g++ --version | head -1
make --version | head -1
echo ""
echo -e "${GREEN}════════════════════════════════════════${NC}"
echo -e "${GREEN}Setup concluído!${NC}"
echo -e "${GREEN}════════════════════════════════════════${NC}"
echo ""
echo -e "${YELLOW}Próximo passo:${NC}"
echo "  ./build.sh"
echo ""
