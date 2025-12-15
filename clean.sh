#!/bin/bash
# Script de Limpeza - 172source
# Remove todos os binários compilados
# Execute: ./clean.sh

set -e

GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'

echo -e "${YELLOW}Limpando binários compilados...${NC}"
echo ""

PROJECT_DIR=$(pwd)

# Limpar cgame
if [ -d "$PROJECT_DIR/cgame" ]; then
    echo "Limpando cgame..."
    cd $PROJECT_DIR/cgame
    make clean 2>/dev/null || true
    rm -f *.a *.so *.o
fi

# Limpar cnet
if [ -d "$PROJECT_DIR/cnet" ]; then
    echo "Limpando cnet..."
    cd $PROJECT_DIR/cnet
    make clean 2>/dev/null || true
    find . -name "*.o" -delete
    find . -name "*.a" -delete
fi

# Limpar cskill
if [ -d "$PROJECT_DIR/cskill" ]; then
    echo "Limpando cskill..."
    cd $PROJECT_DIR/cskill
    make clean 2>/dev/null || true
    rm -f *.o
fi

cd $PROJECT_DIR

echo ""
echo -e "${GREEN}✓ Limpeza concluída!${NC}"
echo ""
echo "Execute ./build.sh para recompilar"
echo ""
