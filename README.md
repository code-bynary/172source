# 🎮 172source - MMORPG Server

Servidor de MMORPG (Massively Multiplayer Online Role-Playing Game) desenvolvido em C/C++.

## 📊 Estatísticas do Projeto

- **Total de arquivos**: ~13,926
- **Linguagens**: C, C++ (gnu++23), Lua
- **Skills implementadas**: 6,750+
- **Servidores**: 11 componentes distribuídos

## 🏗️ Arquitetura

### Componentes Principais

```
172source/
├── cgame/          (1,133 arquivos) - Motor do Jogo
│   ├── gs/         - Game Server core
│   ├── collision/  - Sistema de colisão
│   ├── libcm/      - Biblioteca comum
│   └── lua/        - Integração Lua
├── cnet/           (5,664 arquivos) - Camada de Rede
│   ├── gamed/      - Game Server principal
│   ├── gdeliveryd/ - Delivery Server
│   ├── gauthd/     - Authentication
│   ├── gamedbd/    - Database Server
│   ├── gfaction/   - Facções/Clãs
│   ├── glinkd/     - Gateway/Link Server
│   └── ...         - Outros serviços
├── cskill/         (6,777 arquivos) - Sistema de Habilidades
│   └── skills/     - 6,750+ skills diferentes
├── header/         - Headers compartilhados
├── iolib/          - Biblioteca I/O
└── share/          - Recursos compartilhados
```

## 🚀 Build e Instalação

### Pré-requisitos

- GCC/G++ (C++20 ou superior)
- GNU Make
- OpenSSL development libraries
- PCRE (Perl Compatible Regular Expressions)
- Lua 5.3

### Setup Rápido

```bash
# 1. Instalar dependências
chmod +x setup.sh
sudo ./setup.sh

# 2. Compilar projeto
chmod +x build.sh
./build.sh
```

### Build Manual

```bash
# Compilar cgame
cd cgame
make clean
make all

# Compilar cnet
cd ../cnet
make all

# Compilar cskill
cd ../cskill
make all
```

## 🎯 Funcionalidades

### Sistemas de Gameplay
- ⚔️ Sistema de Combate (PvE e PvP)
- 🏟️ Arena e Duelos
- 🐉 NPCs com IA
- 🐾 Sistema de Pets
- 🐴 Montarias
- 📜 Sistema de Missões/Tarefas
- ⚡ 6,750+ Habilidades diferentes
- 🎒 Sistema de Itens
- 💰 Economia e Trading

### Sistemas Sociais
- 👥 Facções/Clãs
- 🤝 Sistema de Equipes
- 💬 Chat (provavelmente)
- 🏆 Rankings

### Infraestrutura
- 🔐 Sistema de Autenticação
- 🗄️ Múltiplos servidores de banco de dados
- 📡 Gateway/Link servers
- 📊 Sistema de logs
- 🛡️ Anti-cheat/Anti-bot

## 🛠️ Tecnologias

- **C** (gnu18 standard)
- **C++** (gnu++20/23 standard)
- **Lua** - Scripting
- **OpenSSL** - Criptografia
- **PCRE** - Regular Expressions
- **pthread** - Multi-threading
- **LuaBridge** - Ponte C++/Lua

## 📦 Componentes Compilados

Após build bem-sucedido:

### Bibliotecas
- `cgame/libcm.a` (~1.7 MB)
- `cgame/libonline.a` (~151 KB)
- `cskill/libskill.so` (~160 MB!)

### Servidores
- Game Server (`gamed`)
- Delivery Server (`gdeliveryd`)
- Auth Server (`gauthd`)
- Database Server (`gamedbd`)
- Faction Server (`gfaction`)
- Link/Gateway Server (`glinkd`)
- Unique Names Server (`uniquenamed`)
- Log Service (`logservice`)

## 📖 Documentação

- [BUILD_GUIDE.md](BUILD_GUIDE.md) - Guia completo de build e deploy
- Análise detalhada do projeto (veja commits iniciais)

## 🔧 Scripts Disponíveis

- `setup.sh` - Instala todas dependências
- `build.sh` - Compila todo projeto automaticamente
- `clean.sh` - Remove binários para rebuild limpo

## ⚙️ Configuração

Após compilar, você precisará:

1. Configurar banco de dados
2. Ajustar IPs e portas nos configs
3. Configurar conexões entre servidores
4. Setup de logs

(Consulte BUILD_GUIDE.md para detalhes)

## 🚦 Executando

```bash
# Ordem recomendada de start dos servidores:
# 1. Database Server
# 2. Auth Server
# 3. Game Server
# 4. Delivery Server
# 5. Link Server

# Exemplo (ajuste conforme seus configs):
cd cnet/gamedbd && ./gamedbd &
cd cnet/gauthd && ./gauthd &
cd cnet/gamed && ./gamed &
cd cnet/gdeliveryd && ./gdeliveryd &
cd cnet/glinkd && ./glinkd &
```

## 🐛 Troubleshooting

### Erro de compilação
```bash
# Reinstalar dependências
sudo ./setup.sh

# Rebuild limpo
./clean.sh
./build.sh
```

### Library not found
```bash
export LD_LIBRARY_PATH=/caminho/para/172source/cskill:$LD_LIBRARY_PATH
```

Mais soluções em [BUILD_GUIDE.md](BUILD_GUIDE.md).

## 📊 Complexidade

- **Complexidade**: ⭐⭐⭐⭐⭐ (Muito Alta)
- **Código Moderno**: ⭐⭐⭐⭐ (C++20/23)
- **Arquitetura**: ⭐⭐⭐⭐⭐ (Distribuída, profissional)

## 📝 Licença

[Adicionar licença apropriada]

## 🤝 Contribuindo

[Adicionar guidelines]

---

**Projeto de servidor MMORPG completo e robusto!** 🎮
