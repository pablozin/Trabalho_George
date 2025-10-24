# 🧰 Sistema de Gerenciamento de Oficina - **Simas Turbo**

## 📄 Manual Completo em PDF

Para uma visualização mais amigável e detalhada, com imagens e formatação de documento, o **manual completo do usuário** está disponível para download no Google Drive:

📥 [Clique aqui para baixar o Manual do Usuário em PDF](https://drive.google.com/drive/folders/1W7PJCnEHz_Ds1ImuPk8ibB5RmlQWHh9I?usp=sharing)

---

## Visão Geral

O **Simas Turbo** é um sistema de gerenciamento de oficina mecânica desenvolvido em **linguagem C**, operado via **terminal (linha de comando)**. Ele permite o controle completo de clientes, veículos e ordens de serviço, com persistência de dados e geração de relatórios.

### Funcionalidades Principais

* 👤 **Clientes** — Cadastrar, atualizar e remover clientes.
* 🚗 **Veículos** — Cadastrar, atualizar e remover veículos associados a clientes.
* 🧾 **Ordens de Serviço** — Abrir, atualizar e gerenciar o status das ordens.
* 📊 **Relatórios** — Gerar relatórios automáticos em formato `.txt`.
* 💾 **Persistência de Dados** — Todos os dados são salvos em arquivos binários locais (`.dat`).

---

## 🚀 Primeiros Passos: Compilação e Execução

### 🔧 Pré-requisitos

É necessário possuir um compilador C instalado — recomendamos o **GCC (GNU Compiler Collection)**.

#### Verifique se o GCC está instalado:

```bash
gcc --version
```

#### Instalação:

* **Windows (MSYS2):**

```bash
pacman -S mingw-w64-x86_64-gcc
```

* **macOS:**

```bash
xcode-select --install
```

* **Linux (Debian/Ubuntu):**

```bash
sudo apt-get update && sudo apt-get install build-essential
```

### 🧱 Compilando o Programa

1. Baixe o arquivo `oficina.c` deste repositório.
2. Abra o terminal e vá até a pasta onde ele está salvo.

```bash
cd Documentos
```

3. Compile com:

```bash
gcc oficina.c -o SimasTurboGestao
```

Se não houver erros, um executável será criado:

* `SimasTurboGestao.exe` no **Windows**
* `SimasTurboGestao` no **Linux/macOS**

### ▶️ Executando o Sistema

* **Windows:**

```bash
.\SimasTurboGestao.exe
```

* **Linux/macOS:**

```bash
./SimasTurboGestao
```

---

## ⚙️ Utilização do Sistema

### Menu Principal

```
SISTEMA DA OFICINA SIMAS TURBO
1- Gerenciar Clientes
2- Gerenciar Veiculos
3- Gerenciar Ordens de Servico
4- Gerar Relatorios
5- Sair e Salvar
Escolha uma opcao:
```

### 1️⃣ Gerenciar Clientes

* **Cadastrar Cliente:** CPF, nome completo e telefone.
* **Atualizar Cliente:** Edita dados por CPF.
* **Remover Cliente:** Apenas se não houver veículos associados.

### 2️⃣ Gerenciar Veículos

* **Cadastrar:** Placa, modelo, ano e CPF do proprietário.
* **Atualizar:** Modelo e ano.
* **Remover:** Apenas se não houver ordens de serviço vinculadas.

### 3️⃣ Gerenciar Ordens de Serviço

* **Abrir Nova Ordem:** Placa, data (dia mês ano) e descrição.
* **Atualizar Status:**

```
0 - Aguardando Avaliação
1 - Em Reparo
2 - Finalizado
3 - Entregue
```

### 4️⃣ Relatórios Gerados

| Opção | Descrição                             | Arquivo                              |
| :---- | :------------------------------------ | :----------------------------------- |
| 1     | Histórico de serviços de um veículo   | `relatorio_historico_veiculo.txt`    |
| 2     | Ordens abertas em uma data específica | `relatorio_ordens_data.txt`          |
| 3     | Lista de veículos de um cliente       | `relatorio_veiculos_cliente.txt`     |
| 4     | Ordens filtradas por status           | `relatorio_ordens_status.txt`        |
| 5     | Clientes mais recorrentes             | `relatorio_clientes_recorrentes.txt` |

### 5️⃣ Sair e Salvar

Use sempre a opção **5** para encerrar e salvar os dados.

> ❗ Fechar o terminal diretamente causará **perda dos dados não salvos**.

---

## 💾 Gerenciamento de Dados

### Arquivos Binários (.dat)

| Arquivo        | Função                      |
| :------------- | :-------------------------- |
| `clientes.dat` | Dados de clientes           |
| `carros.dat`   | Dados de veículos           |
| `ordens.dat`   | Dados das ordens de serviço |

### 🔐 Backup de Segurança

Faça cópias regulares dos arquivos `.dat` para pendrive, nuvem ou HD externo.

---

## 👥 Autores

* **Pablo Rubens de Moura**
* **José Augusto de Souza Costa**

📘 *Projeto acadêmico desenvolvido para fins de estudo e prática de programação estruturada em C.*
