#!/bin/bash

# Colores para mensajes
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

echo -e "${BLUE}========================================${NC}"
echo -e "${BLUE}     Building OpenGL Sphere Project     ${NC}"
echo -e "${BLUE}========================================${NC}"

# Obtener el directorio del script
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

# Limpiar build anterior
echo -e "${YELLOW}[1/4] Cleaning previous build...${NC}"
rm -rf build

# Crear build y compilar
echo -e "${YELLOW}[2/4] Configuring with CMake...${NC}"
mkdir build
cd build

cmake ..
if [ $? -ne 0 ]; then
    echo -e "${RED}✗ CMake configuration failed!${NC}"
    exit 1
fi

echo -e "${YELLOW}[3/4] Compiling...${NC}"
make -j$(nproc)
if [ $? -ne 0 ]; then
    echo -e "${RED}✗ Compilation failed!${NC}"
    exit 1
fi

# Ejecutar
echo -e "${YELLOW}[4/4] Running...${NC}"
if [ -f "./sphere" ]; then
    echo -e "${GREEN}✓ Compilation successful!${NC}"
    echo -e "${BLUE}========================================${NC}"
    echo -e "${GREEN}Running sphere...${NC}"
    echo -e "${BLUE}========================================${NC}\n"
    ./sphere
else
    echo -e "${RED}✗ Executable not found!${NC}"
    exit 1
fi