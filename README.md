# 2026.2 - Casa Autônoma IoT: Monitoramento e Controle Remoto com ESP32, Blynk Cloud e Interface Web

![Plataforma](https://img.shields.io/badge/Hardware-ESP32%20(30%20pinos)-blue?style=flat-square&logo=espressif)
![Firmware](https://img.shields.io/badge/Firmware-C%2B%2B%20%2F%20Arduino%20IDE-00979D?style=flat-square&logo=arduino)
![Cloud](https://img.shields.io/badge/IoT%20Cloud-Blynk%20REST%20API-23C48E?style=flat-square)
![Frontend](https://img.shields.io/badge/Frontend-HTML5%20%7C%20Tailwind%20CSS%20%7C%20JS-5E35B1?style=flat-square)
![Status](https://img.shields.io/badge/Status-Concluído%20e%20Validado-success?style=flat-square)

> Projeto desenvolvido para a disciplina de **[Nome da Disciplina / Código, ex: DEC0021]** — Sistema de automação residencial baseado em microcontrolador **ESP32**, integrando leitura de sensores ambientais, acionamento de atuadores e supervisão em tempo real por meio de uma interface web própria conectada ao **Blynk Cloud**.

---

## 📑 Sumário

1. [Visão Geral do Projeto](#visão-geral-do-projeto)
2. [Arquitetura do Sistema](#arquitetura-do-sistema)
3. [Hardware e Mapeamento de Pinos (Pinout)](#hardware-e-mapeamento-de-pinos-pinout)
4. [Estrutura do Repositório](#estrutura-do-repositório)
5. [Funcionalidades e Regras de Automação](#funcionalidades-e-regras-de-automação)
6. [Como Configurar e Executar](#como-configurar-e-executar)
7. [Testes e Validação em Bancada](#testes-e-validação-em-bancada)
8. [Autor](#autor)

---

## 🎯 Visão Geral do Projeto

O sistema tem como objetivo automatizar respostas residenciais a eventos ambientais e permitir que o usuário visualize leituras e ajuste parâmetros de ativação remotamente pelo navegador, sem depender exclusivamente de aplicativos proprietários.

O ecossistema integra três camadas principais:
- **Camada Embarcada (ESP32):** Realiza a aquisição analógica dos sensores de chuva, umidade do solo, luminosidade e gás/fumaça em loop não-bloqueante (`millis()`), executando a lógica de decisão local e acionando relés e buzzer.
- **Camada de Nuvem (Blynk Cloud):** Atua como ponte de comunicação bidirecional via Wi-Fi (2.4 GHz), sincronizando leituras e limiares por meio de **Pinos Virtuais (`V0` a `V3`)** e endpoints **API REST** (`/get` e `/update`).
- **Camada de Apresentação (Interface Web):** Painel responsivo em grade 2×2 com gráficos vetoriais **SVG** interativos, controles de limiar em tempo real e alternância entre **Modo Demonstração** (simulação local) e **Modo Blynk Cloud** (hardware real).

---

## 🏗️ Arquitetura do Sistema

A comunicação entre o hardware e a página web ocorre de forma assíncrona através do servidor do Blynk Cloud:

```text
+-----------------------------------+          +-----------------------------------+
|        CAMADA DE HARDWARE         |          |       CAMADA DE APRESENTAÇÃO      |
|      (ESP32 + Placa Expansão)     |          |        (Interface Web HTML)       |
|                                   |          |                                   |
|  [Sensor Chuva] ----> GPIO 32     |          |  [Gráfico Chuva SVG]              |
|  [Sensor Umidade] --> GPIO 35     |          |  [Gráfico Umidade + Limite]       |
|  [Sensor Luz] ------> GPIO 34     |          |  [Gráfico Gás SVG]                |
|  [Sensor Gás] ------> GPIO 33     |          |  [Gráfico Luz + Limite]           |
|                                   |          |                                   |
|  GPIO 23 / GPIO 2 --> [Relé/LED]  |          |  [Modal Perfil & Token Blynk]     |
|  GPIO 14 -----------> [Buzzer]    |          |  [Modo Simulado / Modo Real]      |
+-----------------+-----------------+          +-----------------+-----------------+
                  |                                              ^
                  | Wi-Fi (2.4 GHz)                              | HTTPS REST API
                  | BlynkSimpleEsp32                             | fetch() JSON/Text
                  v                                              |
        +-----------------------------------------------------------------+
        |                      BLYNK CLOUD (BRIDGE)                       |
        |                                                                 |
        |   • V0 (ESP32 -> Web): Leitura ADC Chuva (0 - 4095)             |
        |   • V1 (Web -> ESP32): Limiar de Umidade (0 - 4095)             |
        |   • V2 (Web -> ESP32): Limiar de Luminosidade (0 - 4095)        |
        |   • V3 (Web -> ESP32): Limiar de Gás/Fumaça (0 - 4095)          |
        +-----------------------------------------------------------------+
```

Imagem o Hardware:
<img width="899" height="1599" alt="WhatsApp Image 2026-12-08 at 15 55 30" src="https://github.com/user-attachments/assets/62d6a887-5611-44cd-a0f1-55a8a6149c5d" />


---

## 🔌 Hardware e Mapeamento de Pinos (Pinout)

### Componentes Utilizados
* **Microcontrolador:** DOIT ESP32 DEVKIT V1 (30 pinos, conversor USB-Serial Silicon Labs `CP2102`)
* **Base de Prototipagem:** Placa de expansão ESP32 30 pinos + Protoboard + Jumpers
* **Sensores:** Módulo Sensor de Chuva (haste condutora), Sensor de Umidade do Solo, Sensor de Luminosidade (LDR) e Sensor de Gás/Fumaça (MQ-2)
* **Atuadores:** Módulo Relé 5V (*Active Low*) e Buzzer Ativo 3.3V/5V

### Tabela de Conexões Físicas e Virtuais

| Componente | Tipo | Pino Físico (ESP32) | Pino Virtual (Blynk) | Direção do Dado | Regra de Acionamento |
| :--- | :---: | :---: | :---: | :---: | :--- |
| **Sensor de Chuva** | Entrada Analógica | `GPIO 32` (`D32`) | `V0` | ESP32 $\rightarrow$ Web | Automático se `ADC > 1500` |
| **Sensor de Umidade** | Entrada Analógica | `GPIO 35` (`D35`) | `V1` | Web $\rightarrow$ ESP32 | Aciona se `Leitura > Limite` |
| **Sensor de Luz (LDR)** | Entrada Analógica | `GPIO 34` (`D34`) | `V2` | Web $\rightarrow$ ESP32 | Aciona se `Leitura < Limite` |
| **Sensor de Gás** | Entrada Analógica | `GPIO 33` (`D33`) | `V3` | Web $\rightarrow$ ESP32 | Aciona Buzzer se `Leitura > Limite` |
| **Módulo Relé** | Saída Digital | `GPIO 23` (`D23`) | — | Local (ESP32) | Nível `LOW` (*Active Low*) |
| **LED de Status / Teste** | Saída Digital | `GPIO 2` (`LED_BUILTIN`) | — | Local (ESP32) | Nível `HIGH` (Validação visual) |
| **Buzzer de Alerta** | Saída Digital | `GPIO 14` (`D14`) | — | Local (ESP32) | Nível `HIGH` em alerta de gás |

> **Nota de Bancada:** Para testes isolados do sensor de chuva de 2 pinos sem placa comparadora externa, utiliza-se alimentação em `3V3` e leitura analógica direta no `GPIO 32` (`analogRead(32)`), evitando tensões superiores a `3.3 V` nas entradas ADC da ESP32.

---

## 📂 Estrutura do Repositório

```text
├── firmware/
│   └── casa_autonoma_esp32/
│       └── casa_autonoma_esp32.ino   # Código-fonte C++ para ESP32 (Arduino IDE)
├── web/
│   └── index.html                    # Interface Web completa (HTML5, Tailwind CSS e JS)
├── docs/
│   └── circuito_bancada.jpg          # Fotos da montagem física e capturas do painel
└── README.md                         # Documentação técnica do projeto
```

---

## ⚙️ Funcionalidades e Regras de Automação

1. **Execução Não-Bloqueante (`millis()`):**
   O firmware evita o uso de `delay()` no `loop()`, utilizando temporização com `millis()` para realizar leituras e envios periódicos (a cada `1000 ms`) sem bloquear o `Blynk.run()` nem a recepção de comandos da rede.
2. **Detecção Automática de Chuva (`V0`):**
   Diferente dos demais parâmetros, a detecção de chuva opera com limiar fixo de segurança (`ADC > 1500`) embarcado na ESP32. A placa publica continuamente a leitura bruta (`0` a `4095`) no datastream `V0`, e a interface web consulta `/external/api/get` a cada `1,5 s` para atualizar o gráfico SVG e o status do telhado em tempo real.
3. **Ajuste Dinâmico de Limiares (`V1`, `V2`, `V3`):**
   Os cartões de **Umidade** (`0%–100%`) e **Luz** (`0–400`) permitem entrada numérica direta, incremento fino e botões de pré-seleção (`60%`, `70%`, `80%`). A interface converte automaticamente a escala visual para a resolução ADC de 12 bits da ESP32 (`0` a `4095`) e envia via `GET https://blynk.cloud/external/api/update`.
4. **Modo Demonstração vs. Modo Blynk Cloud:**
   A interface web possui um modal de perfil no cabeçalho onde o usuário pode testar todos os gráficos e regras localmente (**Modo Simulado**) ou inserir seu `BLYNK_AUTH_TOKEN` para operar com o hardware físico (**Modo Blynk Cloud**), persistindo as configurações em `localStorage`.

---

## 🚀 Como Configurar e Executar

### 1. Pré-requisitos
* **Arduino IDE** (v2.x) com o pacote de placas **esp32** (by *Espressif Systems*) instalado.
* Biblioteca **Blynk** (by *Volodymyr Shymanskyy*) instalada via Gerenciador de Bibliotecas da IDE.
* Driver USB **Silicon Labs CP210x** instalado (para reconhecimento da porta `COM` no Windows).
* Conta gratuita no [Blynk Cloud](https://blynk.cloud/).

### 2. Configuração no Blynk Cloud
1. Crie um novo **Template** selecionando Hardware **ESP32** e Conexão **Wi-Fi**.
2. Na aba **Datastreams**, crie 4 pinos virtuais do tipo *Integer* com faixa de `0` a `4095`:
   * `V0` — Leitura Chuva
   * `V1` — Limite Umidade
   * `V2` — Limite Luz
   * `V3` — Limite Gás
3. Crie um **Device** vinculado ao template e copie `BLYNK_TEMPLATE_ID`, `BLYNK_TEMPLATE_NAME` e `BLYNK_AUTH_TOKEN`.

### 3. Gravação do Firmware na ESP32
1. Abra `firmware/casa_autonoma_esp32/casa_autonoma_esp32.ino` na Arduino IDE.
2. Insira suas credenciais do Blynk e da sua rede Wi-Fi (**obrigatoriamente 2.4 GHz**, pois a ESP32 não suporta 5 GHz):
   ```cpp
   #define BLYNK_TEMPLATE_ID "SEU_TEMPLATE_ID"
   #define BLYNK_TEMPLATE_NAME "Casa Autonoma"
   #define BLYNK_AUTH_TOKEN "SEU_AUTH_TOKEN"

   const char* ssid = "SUA_REDE_WIFI_2_4GHZ";
   const char* pass = "SUA_SENHA_WIFI";
   ```
3. Conecte o cabo micro-USB **diretamente na porta USB da placa ESP32** (não na porta de alimentação da base de expansão).
4. Selecione a placa **DOIT ESP32 DEVKIT V1**, a porta `COM` correspondente e `Upload Speed: 115200`. Clique em **Carregar** (segure o botão `BOOT` se o terminal aguardar em `Connecting...`).
5. Abra o **Monitor Serial** em `115200 baud` para confirmar `Ready (ping: ...ms)`.

### 4. Execução da Interface Web
1. Abra o arquivo `web/index.html` em qualquer navegador moderno (Chrome, Edge, Firefox).
2. Clique no **ícone de perfil** no canto superior direito do cabeçalho roxo.
3. Selecione **Modo Blynk Cloud**, cole o seu `BLYNK_AUTH_TOKEN` e clique em **Salvar Configurações**.

---

## 🧪 Testes e Validação em Bancada

Durante o desenvolvimento, foram realizados os seguintes testes de integração ponta a ponta:
* **Calibração da Leitura do Sensor de Chuva:** Validou-se que a leitura analógica (`analogRead(32)`) é mais confiável que a leitura digital (`INPUT_PULLDOWN`) para água comum, pois a condutividade da água gera tensões intermediárias que ultrapassam o gatilho `ADC > 1500` sem necessariamente atingir o limiar lógico alto de `2.5 V`.
* **Sincronização Bidirecional:** Ao umedecer as trilhas do sensor de chuva, o LED interno da ESP32 (`GPIO 2`) acende imediatamente e o gráfico de **Intensidade da Chuva** na interface web atualiza em até `1,5 s` com o status `Chuva detectada • Relé Telhado ATIVO`.

---

## 👤 Autor

* **[Seu Nome Completo]** — Engenharia de Computação
* GitHub: [@seu-usuario](https://github.com/seu-usuario)
