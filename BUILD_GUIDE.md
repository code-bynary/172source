# 🎮 172source MMORPG Server - Comandos de Build

## 📋 Setup Rápido no Servidor Linux

### 1️⃣ Copiar Scripts para o Servidor

No seu **Windows**, navegue até a pasta do projeto e copie para o servidor:

```powershell
# Se tiver SSH configurado
scp build.sh setup.sh clean.sh user@IP-SERVIDOR:/caminho/para/172source/
```

Ou copie manualmente via SFTP/WinSCP.

---

### 2️⃣ No Servidor Linux - Executar Setup

```bash
# SSH no servidor
ssh user@IP-SERVIDOR

# Navegar para o projeto
cd /caminho/para/172source

# Dar permissões
chmod +x setup.sh build.sh clean.sh

# Instalar dependências (PRIMEIRA VEZ)
sudo ./setup.sh
```

O script `setup.sh` instala:
- GCC/G++ (compiladores C/C++)
- Make
- OpenSSL development libs
- PCRE (regex library)
- Lua 5.3

**Distros suportadas**: Ubuntu, Debian, CentOS, Fedora, Arch Linux

---

### 3️⃣ Compilar o Projeto

```bash
# Build completo
./build.sh
```

O script:
1. ✅ Verifica dependências
2. ✅ Ajusta paths automaticamente
3. ✅ Compila cgame (Game Engine)
4. ✅ Compila cnet (Network Layer)
5. ✅ Compila cskill (Skills System - 6750+ skills!)
6. ✅ Lista todos binários gerados

**Tempo estimado**: 5-15 minutos (depende do hardware)

---

## 🔧 Comandos Úteis

### Recompilar Tudo
```bash
./clean.sh
./build.sh
```

### Compilar Apenas um Módulo

**cgame:**
```bash
cd cgame
make clean
make all
```

**cnet:**
```bash
cd cnet
make clean
make all
```

**cskill:**
```bash
cd cskill
make clean
make all
```

### Ver Binários Gerados
```bash
# Bibliotecas (.a, .so)
find . -name "*.a" -o -name "*.so"

# Executáveis
find . -type f -executable -name "*d"
```

---

## 📦 Componentes Compilados

Após o build bem-sucedido, você terá:

### Bibliotecas
- `cgame/libcm.a` - Common library
- `cgame/libonline.a` - Online library
- `cgame/collision/libTrace.a` - Collision system
- `cskill/libskill.so` - Skills library (160MB!)

### Servidores
- `cnet/gamed/` - Game Server (principal)
- `cnet/gdeliveryd/` - Delivery Server
- `cnet/gauthd/` - Authentication Server
- `cnet/gamedbd/` - Game Database Server
- `cnet/gfaction/` - Faction/Guild Server
- `cnet/glinkd/` - Link/Gateway Server
- `cnet/uniquenamed/` - Unique Names Server
- `cnet/logservice/` - Log Service

---

## ⚙️ Configuração Pós-Build

### 1. Verificar Configurações

Procure por arquivos de config:
```bash
find . -name "*.conf" -o -name "*.cfg" -o -name "*.xml"
```

### 2. Banco de Dados

Se houver banco de dados, você precisará:
- MySQL/PostgreSQL instalado
- Schemas/tabelas criadas
- Configurar connection strings

### 3. Ajustar IPs e Portas

Edite configs para definir:
- IP do servidor
- Portas de cada serviço
- Conexões entre servidores

---

## 🚀 Executando os Servidores

### Ordem Recomendada de Início

```bash
# 1. Database Server
cd cnet/gamedbd
./gamedbd &

# 2. Auth Server
cd ../gauthd
./gauthd &

# 3. Game Server
cd ../gamed
./gamed &

# 4. Delivery Server
cd ../gdeliveryd
./gdeliveryd &

# 5. Link Server (Gateway)
cd ../glinkd
./glinkd &
```

**Nota**: Ordem e comandos exatos dependem dos configs.

---

## 🐛 Troubleshooting

### Erro: "Permission denied"
```bash
chmod +x *.sh
chmod +x cnet/*/[executável]
```

### Erro: "library not found"
```bash
# Adicionar ao LD_LIBRARY_PATH
export LD_LIBRARY_PATH=/caminho/para/172source/cskill:$LD_LIBRARY_PATH

# Ou permanente em ~/.bashrc
echo 'export LD_LIBRARY_PATH=/caminho/para/172source/cskill:$LD_LIBRARY_PATH' >> ~/.bashrc
```

### Erro de Compilação
```bash
# Ver log detalhado
./build.sh 2>&1 | tee build.log

# Verificar se tem todas dependências
sudo ./setup.sh
```

### Porta já em uso
```bash
# Ver o que está usando a porta
sudo netstat -tuln | grep PORTA
sudo lsof -i :PORTA

# Matar processo
sudo kill -9 PID
```

---

## 📊 Monitoramento

### Ver Processos Rodando
```bash
ps aux | grep -E "gamed|gdeliveryd|gauthd|glinkd"
```

### Ver Uso de Recursos
```bash
top -p $(pgrep -d',' -f gamed)
```

### Logs
```bash
# Se tiver logservice rodando
tail -f /caminho/logs/*.log

# Ou usar journalctl se rodando como serviço
journalctl -u gamed -f
```

---

## 🔄 Atualização do Código

```bash
# Parar servidores
killall gamed gdeliveryd gauthd glinkd gamedbd

# Limpar e recompilar
./clean.sh
./build.sh

# Reiniciar servidores
# (comandos de start aqui)
```

---

## 📁 Estrutura de Diretórios Pós-Build

```
172source/
├── cgame/
│   ├── libcm.a          ✓ Compilado
│   ├── libonline.a      ✓ Compilado
│   └── gs/              ✓ Game Server core
├── cnet/
│   ├── gamed/           ✓ Executável principal
│   ├── gdeliveryd/      ✓ Delivery server
│   ├── gauthd/          ✓ Auth server
│   └── ...
├── cskill/
│   └── libskill.so      ✓ Skills (160MB)
├── build.sh             ← Script de build
├── setup.sh             ← Setup de dependências
└── clean.sh             ← Limpar binários
```

---

## ✅ Checklist de Deploy

- [ ] Copiar código para servidor Linux
- [ ] Executar `sudo ./setup.sh`
- [ ] Executar `./build.sh`
- [ ] Verificar binários gerados
- [ ] Configurar arquivos de config
- [ ] Setup de banco de dados (se necessário)
- [ ] Ajustar IPs e portas
- [ ] Configurar firewall/portas
- [ ] Testar conexão entre servidores
- [ ] Criar scripts de start/stop
- [ ] Configurar log rotation
- [ ] Setup de monitoramento

---

## 🆘 Precisa de Ajuda?

**Erros comuns e soluções já estão no Troubleshooting acima.**

Para debug avançado:
```bash
# Build com verbose
cd cgame
make V=1

# Verificar dependências de biblioteca
ldd cgame/gs/gamed

# Testar manualmente cada componente
cd cnet/gamed
./gamed --help
```

---

Boa sorte com o build! 🚀
