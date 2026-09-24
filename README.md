<div align="center">
  <img src="./src/assets/Cover.png" alt="Olho D'água Banner" width="100%">
</div>

<br/>

# 💧 Olho D'água

O **Olho D'água** é um ecossistema de Internet das Coisas (IoT) voltado para o monitoramento inteligente de bebedouros em ambientes universitários e corporativos. Integrando **hardware embarcado** (baseado em ESP32 e FreeRTOS) e uma **interface web moderna**, o sistema fornece dados em tempo real sobre a qualidade da água, consumo e temperatura, otimizando a manutenção preventiva e a experiência dos usuários.

---

## 🚀 Sobre o Projeto

Em grandes campus universitários, a gestão e manutenção de bebedouros costumam ser reativas. O Olho D'água resolve esse problema monitorando sensores em tempo real e transmitindo as informações via protocolos de comunicação IoT (MQTT) para uma plataforma centralizada.

### 🎯 Objetivos
- **🌡️ Monitoramento Térmico:** Garantir que a água esteja na temperatura ideal para consumo.
- **🚰 Manutenção Preditiva:** Acompanhar o fluxo e o volume acumulado para estimar a vida útil do filtro e indicar a necessidade de troca antes de ocorrer desabastecimento ou degradação da água.
- **📍 Acessibilidade:** Permitir que alunos e servidores verifiquem a temperatura e o estado do bebedouro mais próximo antes de se deslocarem.

---

## 🛠️ Arquitetura do Sistema

O repositório é composto por módulos bem definidos:

1. **Firmware (Embarcado - ESP32):**
   - Desenvolvido em **C++** com **PlatformIO**.
   - Utiliza tarefas concorrentes, filas (*Queues*), semáforos e eventos (*Event Groups*) do FreeRTOS para leitura de sensores, gerenciamento de tela OLED e publicação MQTT.
2. **Backend & Protocolos:**
   - Comunicação via protocolo **MQTT** para rápida transmissão de dados com baixo overhead.
3. **Front-end Web:**
   - Interface em **Next.js**, **Tailwind CSS** e **Lucide React** para visualização intuitiva dos status dos bebedouros.

---

## 📁 Estrutura do Projeto (Firmware)

A estrutura de pastas no repositório de firmware está organizada da seguinte forma:

```text
.
├── platformio.ini         # Configuração do PlatformIO / Libs / Board
└── src
    ├── app/               # Configurações globais, pins e tipos do app
    │   ├── globals/       # Filas (Queues), Semáforos e Grupos de Eventos
    │   └── init/          # Inicialização dos serviços da aplicação
    ├── connection/        # Gerenciamento de conexões (WiFi, MQTT e Tasks)
    ├── display/           # Controle do display OLED, telas e ícones
    ├── memory/            # Gerenciamento de memória não-volátil / NVS
    ├── sensors/           # Drivers e Tasks dos sensores (Temperatura e Fluxo)
    ├── utils/             # Sistema de Logging e utilitários
    └── main.cpp           # Ponto de entrada (setup e loop)
```

---

## ✨ Funcionalidades

- **🌡️ Temperatura em Tempo Real:** Leitura dinâmica com cards responsivos no painel web.
- **🚰 Medição de Fluxo de Água:** Monitoramento contínuo da vida útil do filtro (`waterflow`).
- **📺 Interface no Dispositivo:** Tela OLED no bebedouro exibindo ícones e alertas de status para o usuário local.
- **🔍 Filtro Dinâmico por Setor:** Localização rápida dos bebedouros por blocos ou prédios do campus.
- **📶 Integração MQTT:** Envio contínuo de telemetria para brokers centralizados.

---

## 🧰 Tecnologias Utilizadas

### Firmware / Hardware
- **Linguagem / Framework:** C++ / Arduino / FreeRTOS
- **Toolchain:** PlatformIO
- **Hardware:** Microcontrolador ESP32
- **Sensores:** DS18B20, YF-B1
- **Display:** Tela OLED via I2C/SPI

---

## 🔧 Como Executar o Projeto

### Pré-requisitos

- [VS Code](https://code.visualstudio.com/) com a extensão **PlatformIO IDE** instalada.
- Placa ESP32 conectada via USB.
- Node.js e Docker (para execução do painel Web, se aplicável).

### Passos para Compilação e Upload (Firmware)

1. **Clone o repositório:**
   ```bash
   git clone https://github.com/seu-usuario/olho-dagua.git
   cd olho-dagua
   ```

2. **Configure as variáveis de ambiente:**
   Navegue até `src/app/` e crie o arquivo `env.hpp` com base no `env-example.hpp`:
   ```bash
   cp src/app/env-example.hpp src/app/env.hpp
   ```
   *Edite `env.hpp` com as suas credenciais de Wi-Fi e broker MQTT.*

3. **Compilar o firmware:**
   ```bash
   pio run
   ```

4. **Fazer upload para o ESP32:**
   ```bash
   pio run --target upload
   ```

5. **Monitorar logs seriais:**
   ```bash
   pio device monitor
   ```

---

## 👥 Autores

Desenvolvido com dedicação por:

<table>
  <tr>
    <td align="center">
      <a href="https://github.com/Miguel-Edson">
        <img src="https://github.com/Miguel-Edson.png" width="100px;" alt="Miguel Edson"/>
        <br />
        <sub><b>Miguel Edson</b></sub>
      </a>
    </td>
    <td align="center">
      <a href="https://github.com/pab-h">
        <img src="https://github.com/pab-h.png" width="100px;" alt="pab-h"/>
        <br />
        <sub><b>pab-h</b></sub>
      </a>
    </td>
  </tr>
</table>

