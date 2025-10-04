#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

class trace_route {
    // Implementação futura
};


int main() {
    FILE *fp;           // Para ler a saída do comando ping
    FILE *fp_out;       // Para escrever no arquivo de saída    
    char buffer[512]; // aumentei o buffer para mais segurança
    double tempo_total = 0;
    int qtd_pings = 0;
    time_t inicio = time(NULL);

        // Abre o arquivo de saída
    fp_out = fopen("saida.txt", "w");
    if (fp_out == NULL) {
        perror("Erro ao criar o arquivo de saída");
        exit(1);
    }
    int i = 0;
    while (time(NULL) - inicio < 60) {                      // Executa por 60 segundos
        // Executa o comando ping
#ifdef _WIN32
        // ping -n = numeros de pacores, -w = tempo de espera em ms, r = read
        fp = popen("ping -n 1 -w 1000 8.8.8.8", "r");       // Comando para Windows
#else   // ping -c = numeros de pacores, -W = tempo de espera em segundos, r = read
        fp = popen("ping -c 1 -W 1 8.8.8.8", "r");          // Comando para Linux/Mac
#endif
        if (fp == NULL) {
            perror("Erro ao executar o comando ping");
            exit(1);
        }

        // Lê a saída do comando ping
        while (fgets(buffer, sizeof(buffer), fp) != NULL) {
            char *ptr = strstr(buffer, "tempo=");
            if (!ptr) {
                ptr = strstr(buffer, "time=");
            }
            if (ptr) {
                // Agora procura o número depois de "tempo=" ou "time="
                double tempo;
                // pula para depois do '='
                ptr = strchr(ptr, '=');
                if (ptr != NULL) {
                    ptr++; // anda um caractere para depois do '='
                    if (sscanf(ptr, "%lf", &tempo) == 1) {
                        tempo_total += tempo;
                        qtd_pings++;
                        i++;
                        // Gerar timestamp atual
                        time_t now = time(NULL);
                        struct tm *tm_info = localtime(&now);
                        char timestamp[32];
                        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm_info);
                        fprintf(fp_out, "%d,%s,%.2f\n", i, timestamp, tempo); // Exemplo de saída CSV
                        printf("%d Ping: %.2f ms\n", i, tempo);
                    }
                }
            }
        
        }
        pclose(fp);
        // Espera 1 segundo antes do próximo ping
#ifdef _WIN32
        Sleep(1000);
#else
        sleep(1);
#endif
    }

    if (qtd_pings > 0) {
        fprintf(fp_out, "\nMedia de ping em 1 minuto: %.2f ms\n", tempo_total / qtd_pings);
        printf("\nMedia de ping em 1 minuto: %.2f ms\n", tempo_total / qtd_pings);
    } else {
        fprintf(fp_out, "\nNenhuma resposta de ping recebida.\n");
        printf("\nNenhuma resposta de ping recebida.\n");
    }

    fclose(fp_out);
    return 0;
}
