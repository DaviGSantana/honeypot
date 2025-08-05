# 🛡️ Fake SSH Honeypot em C

Este projeto é um honeypot escrito em C que simula um serviço SSH falso para capturar tentativas de login de atacantes.

## 🚀 Funcionalidades

- Escuta na porta 2222
- Registra IP, usuário, senha e timestamp
- Salva os dados em `logs/log.txt`

## 🔧 Compilação

```bash
gcc honeypot.c -o honeypot
sudo ./honeypot
