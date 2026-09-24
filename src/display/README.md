# 🖥️ Módulo Display (Interface de Usuário)

O módulo `display` é responsável por toda a interface visual embarcada do **Olho D'água**. Ele gerencia o hardware da tela (OLED/LCD) e renderiza as informações de forma clara para o usuário final diretamente no bebedouro, operando de forma não-bloqueante junto ao FreeRTOS.

## 📂 Estrutura do Diretório

Para garantir a organização e facilitar a manutenção da interface, o módulo é subdividido nas seguintes responsabilidades:

- **`init/`**: Responsável pela configuração física do hardware. Contém as rotinas de inicialização do barramento (ex: I2C ou SPI) e a alocação do buffer da biblioteca gráfica (como U8g2 ou Adafruit GFX).
- **`tasks/`**: Contém a tarefa (Task) do FreeRTOS responsável por gerenciar o ciclo de vida do display. É aqui que o firmware decide **o que** mostrar e **quando** atualizar, consumindo os dados vindos das filas do sistema (`globals`).
- **`screens/`**: Armazena a lógica de desenho de cada tela isoladamente.
  - **Barra de Status:** Elemento global que exibe dados contínuos (status de conexão, saúde dos sensores, data de última atualização).
  - **Tela de Temperatura:** Focada em mostrar a temperatura atual da água de forma limpa e direta.
  - **Tela de Status do Filtro:** Exibe a vida útil do elemento filtrante e possíveis alertas de manutenção (Excelente, Atenção, Trocar).
- **`icons/`**: Repositório de recursos visuais estáticos. Contém os arrays de bytes (Bitmaps/XBM) para os ícones utilizados na interface, como indicadores de Wi-Fi, termômetros, gotas d'água e ícones de erro.

## 🎨 Arquitetura de Renderização

O display é atualizado com base em um padrão de *State Machine* (Máquina de Estados) gerenciado pela tarefa principal do display. Isso permite a alternância suave entre a Tela de Temperatura e a Tela de Filtro, mantendo a Barra de Status sempre persistente ou visível conforme a necessidade.

---
*Este módulo foi desenhado para ser totalmente assíncrono. O display é atualizado sem interromper a leitura crítica dos sensores ou a comunicação de rede.*