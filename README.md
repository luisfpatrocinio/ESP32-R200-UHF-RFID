# 📡 Integração ESP32 + R200 UHF RFID Reader

Este repositório contém uma implementação modular de um driver para controlar o módulo leitor **R200 UHF RFID** (comumente encontrado como YPD-R200) utilizando um **ESP32**.

O projeto foi desenhado para ser didático, separando as configurações de hardware, a lógica do protocolo (driver) e a aplicação principal. É ideal para quem está estudando comunicação UART, protocolos baseados em bytes hexadecimais e RF.

## 🎯 Funcionalidades

- [x] **Comunicação UART:** Implementação robusta a 115200 bps.
- [x] **Protocolo Completo:** Cálculo automático de Checksum e empacotamento de frames (`0xAA` ... `0xDD`).
- [x] **Leitura de Tags (Polling):** Comando para leitura única (Single Poll) com parsing de EPC e RSSI.
- [x] **Modularidade:** Código separado em `.h` e `.cpp` para fácil reutilização.
- [x] **Feedback de Sinal:** Conversão e interpretação da força do sinal (RSSI).

## 🛠️ Hardware Necessário

1. **ESP32** (Qualquer modelo, testado no DevKit V1).
2. **Módulo R200 UHF RFID** (YPD-R200 ou similar).
3. **Antena UHF** (Cerâmica ou Externa) - **Obrigatório!**
4. **Tags RFID UHF** (EPC Gen2 / ISO18000-6C).
5. Jumpers para conexão.

## ⚡ Esquema de Ligação

> **⚠️ ATENÇÃO:** O R200 possui picos de consumo de até 400mA durante a leitura. Alimente-o preferencialmente pelo pino `5V` ou `VIN` do ESP32 (conectado à USB), e não pelo pino 3.3V, para evitar reinicializações (Brownout).

| R200 Pin | ESP32 Pin         | Observação              |
| :------- | :---------------- | :---------------------- |
| **5V**   | **VIN / 5V**      | Alimentação principal   |
| **GND**  | **GND**           | Terra comum (Essencial) |
| **RXD**  | **GPIO 17 (TX2)** | ESP envia comandos      |
| **TXD**  | **GPIO 16 (RX2)** | ESP recebe respostas    |

> **🔥 PERIGO:** **NUNCA** alimente o módulo R200 sem a antena conectada. A energia de rádio retornará para o circuito e queimará o amplificador de potência (PA) do módulo instantaneamente.

## 📂 Estrutura do Projeto

```text
├── src/
│   ├── main.cpp        # Lógica principal (Setup e Loop de leitura)
│   ├── R200.cpp        # Implementação do protocolo (O "trabalho pesado")
│   └── Config.h        # Definições de pinos e constantes globais
├── include/
│   └── R200.h          # Cabeçalho da biblioteca e estruturas
└── README.md           # Este arquivo
```

## 🧠 Detalhes Técnicos (Para Estudo)

Se você está usando este projeto para aprender, preste atenção nestes três pontos chave do código:

### 1. O Protocolo de Checksum

O R200 ignora qualquer comando se a matemática não bater. O Checksum é calculado somando todos os bytes do pacote (exceto o Header `0xAA` e o End `0xDD`).

- **Lógica:** `Soma total & 0xFF`.
- **Por que?** Isso garante que ruídos na linha serial não transformem um comando de "Ler" em "Gravar", protegendo suas tags.
- _Veja a função `calculateChecksum` em `R200.cpp`._

### 2. UART Assíncrona e Buffers

O ESP32 pode ser muito mais rápido que a chegada dos dados via Serial. Por isso, não usamos `delay()` no recebimento. O método `processIncomingData` vai montando o pacote byte a byte a cada ciclo do processador até encontrar o byte final `0xDD`. Isso evita travamentos do código.

### 3. Timing de Polling

O módulo aquece se ficar lendo sem parar. Implementamos um "Timer Non-Blocking" no `main.cpp` para ler a cada 100ms. Isso dá tempo para o hardware de RF esfriar e estabiliza a fonte de energia.

## 🚀 Como Usar

1. Clone este repositório.
2. Abra o projeto no **VS Code (PlatformIO)** ou **Arduino IDE**.
3. Verifique o arquivo `Config.h` se os pinos batem com sua montagem.
4. Conecte a antena e o hardware.
5. Faça o Upload e abra o Monitor Serial em **115200**.

## 📝 Exemplo de Saída (Serial)

```text
--- Iniciando Sistema de Teste R200 RFID ---
Hardware Version RAW: 00 03 00 0B 4D 31 30 30 20 56 32
-----------------------------
TAG DETECTADA | EPC: E200001B05080136196096A4
RSSI (Raw): 0xC9 -> Qualidade: Excelente (Muito Perto)
```

## 📄 Licença

Este projeto é de código aberto (MIT). Sinta-se livre para usar, estudar e modificar.
