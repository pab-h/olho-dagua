# 🧠 Módulo de Memória

O módulo de **Memória** é o componente responsável pelo gerenciamento de persistência de dados e estados do firmware do **Olho D'água**. Ele garante que configurações críticas e estados dos sensores (como o ciclo de vida do filtro) sejam preservados mesmo após reinicializações ou quedas de energia.

## 📂 Estrutura do Módulo

O módulo está organizado em duas responsabilidades principais para garantir a separação de conceitos e a integridade dos dados:

### 1. 🏁 Init (Inicialização)
Responsável pela configuração inicial e verificação da saúde do armazenamento.
- **Boot Check:** Verifica se a partição de memória (EEPROM ou NVS) está íntegra.
- **Default Loading:** Carrega valores padrão caso seja a primeira inicialização do dispositivo.
- **Setup:** Reserva o espaço necessário para as variáveis de estado do sistema.

### 2. 🔄 Tasks (Tarefas)
Responsável pela lógica operacional e manipulação de dados em tempo de execução.
- **Write Operations:** Gerencia o momento seguro para salvar novos dados (evitando desgaste excessivo da memória flash).
- **Read Operations:** Recupera os dados de temperatura histórica ou status do filtro para exibição no display.
- **Consistency Task:** Garante que o que está na memória RAM esteja sincronizado com a memória física.

## 🛠️ Tecnologias e Métodos
- **NVS/EEPROM:** Dependendo da plataforma (ESP32/Arduino), utiliza o sistema de armazenamento não volátil.
- **Wear Leveling:** Estratégias para prolongar a vida útil da memória do hardware.

---
*Este módulo é fundamental para que o status do filtro "Substituir" ou "Excelente" não seja perdido ao desligar o bebedouro.*