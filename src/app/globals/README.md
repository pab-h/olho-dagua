# 🌐 Módulo Globals (Recursos Compartilhados)

O diretório `globals` centraliza todos os recursos globais e primitivas de sincronização do **FreeRTOS** utilizados no firmware do **Olho D'água**. Este módulo é o "coração" da comunicação entre tarefas, permitindo que diferentes partes do sistema (Sensores, Display, Memória) troquem dados de forma segura e eficiente.

## 📂 Estrutura do Módulo

O módulo é dividido para organizar os diferentes tipos de mecanismos de IPC (Inter-Process Communication):

### 1. 📂 Queue (Filas)
Responsável por gerenciar as filas de mensagens do FreeRTOS.
- **Data Flow:** Utilizado para enviar dados brutos dos sensores de temperatura e fluxo para as tarefas de processamento ou exibição.
- **Buffer:** Garante que mensagens não sejam perdidas caso uma tarefa esteja ocupada processando dados anteriores.

### 2. 📂 Semaphore (Semáforos / Mutex)
Responsável pelo controle de acesso a recursos compartilhados e sincronização.
- **Resource Protection:** Utiliza *Mutexes* para garantir que duas tarefas não tentem escrever no display ou acessar a memória I2C ao mesmo tempo.
- **Sync:** Semáforos binários para notificar tarefas sobre eventos críticos (ex: interrupção de um sensor de fluxo).

## ⚠️ Boas Práticas
- **Não bloqueie o core:** Evite tempos de espera infinitos (`portMAX_DELAY`) em recursos críticos sem necessidade.
- **Thread Safety:** Sempre utilize os semáforos definidos aqui ao acessar hardware compartilhado.

---
*Este módulo garante a estabilidade do sistema multitarefa, permitindo que o Olho D'água monitore a água em tempo real sem travamentos.*