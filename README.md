# Monitor de Latência de Rede

Este é um programa simples em C projetado para monitorar a latência da rede, enviando pings contínuos para um destino específico (`8.8.8.8` por padrão) e registrando os resultados.

---

## Funcionalidades Atuais

-   **Monitoramento Contínuo**: O programa executa pings a cada segundo por um período de 60 segundos.
-   **Extração de Latência**: Ele analisa a saída do comando `ping` para extrair o tempo de resposta em milissegundos (ms).
-   **Compatibilidade**: O código é compatível com Windows e sistemas baseados em Unix (Linux, macOS), ajustando automaticamente o comando de ping necessário.
-   **Registro de Dados**: Cada resposta de ping bem-sucedida é registrada em um arquivo `saida.txt` no formato CSV (`ID,Timestamp,Latencia`).
-   **Cálculo de Média**: Ao final do período de monitoramento, o programa calcula e exibe a latência média de todos os pings bem-sucedidos.

---

## Como Compilar e Executar

### Compilação

Você pode compilar o programa usando um compilador C como o GCC:
```bash
gcc seu_arquivo.c -o monitor_latencia
