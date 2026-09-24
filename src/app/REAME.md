# ⚙️ Módulo App (Core da Aplicação)

O diretório `app` atua como o cérebro e o orquestrador principal do firmware do **Olho D'água**. É aqui que as configurações vitais do hardware, as variáveis de ambiente e os recursos de sistema são definidos, centralizando o controle de toda a aplicação.

## 📂 Estrutura do Diretório

Este módulo organiza a configuração base e a inicialização de todo o sistema:

- **`globals/`**: Contém as primitivas de sincronização e comunicação do FreeRTOS (Filas, Semáforos, Mutexes). É a ponte segura para o trânsito de dados entre as diferentes tarefas (Tasks) rodando em paralelo.
- **`init/`**: Responsável pelo fluxo principal de boot. É aqui que os periféricos, módulos internos (como a memória) e as tarefas do FreeRTOS são validados e inicializados na ordem correta.
- **`pins.hpp`**: O mapa físico do projeto. Centraliza a definição de todos os pinos do microcontrolador (I2C, Sensores, Display). Facilita a manutenção caso o layout do hardware mude.
- **`env.hpp` e `env-example.hpp`**: Gerenciamento de credenciais e configurações sensíveis (Wi-Fi, MQTT, APIs).

## 🔒 Boas Práticas e Segurança (Env)

O arquivo `env.hpp` lida com dados sensíveis de rede e **NÃO DEVE** ser incluído no controle de versão (deve estar listado no seu `.gitignore`).

**Para configurar um novo ambiente de desenvolvimento:**
1. Faça uma cópia do arquivo `env-example.hpp`.
2. Renomeie a cópia para `env.hpp`.
3. Preencha as constantes com as credenciais da sua rede local ou ambiente de testes.

---
*Manter a configuração centralizada neste módulo garante que o restante do firmware seja modular, facilitando a troca de sensores ou displays sem afetar a lógica central.*