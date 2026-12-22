# Aula extra 6: Instalando no Windows com WSL

## Código da aula

[`ola.c`](ola.c)

## Comandos da aula

No PowerShell, como administrador (depois reinicie o computador):

```powershell
wsl --install
```

No Ubuntu:

```bash
sudo apt update
sudo apt install build-essential clang gdb git
clang --version
git --version
mkdir ~/curso-c
cd ~/curso-c
clang ola.c -o ola
./ola
```

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`.
