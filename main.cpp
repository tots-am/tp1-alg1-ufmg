#include <cstdio>
#include <vector>

using namespace std;

int main() {
    int N;
    // 1. LEITURA INICIAL: 
    // Lemos N e verificamos se a leitura foi bem-sucedida
    scanf("%d", &N);
    // g[i] armazena quem o gato 'i' segue. 
    // in_degree[i] conta quantos gatos seguem o gato 'i'.
    // Usamos N+1 para trabalhar com os índices de 1 a N conforme o problema.
    vector<int> g(N + 1);
    vector<int> in_degree(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        // Lemos cada vínculo e incrementamos o grau de entrada do destino.
        scanf("%d", &g[i]);
        in_degree[g[i]]++;
    }
    // 3. IDENTIFICAÇÃO DE RAÍZES:
    // Uma "raiz" é um gato que ninguém é leal a ele (in_degree == 0).
    // Esses gatos são o início de "caudas" que eventualmente entram em um ciclo.
    vector<int> raizes;
    for (int i = 1; i <= N; i++) {
        if (in_degree[i] == 0) {
            raizes.push_back(i);
        }
    }
    // 4. LÓGICA DE CONEXÃO:
    // CASO A: Não existem raízes. O grafo é composto apenas por ciclos puros.
    if (raizes.empty()) {
        vector<int> estado(N + 1, 0); // 0: não visto, 1: explorando caminho, 2: finalizado
        vector<int> ciclos;
        for (int i = 1; i <= N; i++) {
            if (estado[i] == 0) {
                int atual = i;
                // Percorre o caminho até encontrar alguém já visitado
                while (estado[atual] == 0) {
                    estado[atual] = 1;
                    atual = g[atual];
                }
                // Se o nó encontrado tem estado 1, detectamos um novo ciclo.
                if (estado[atual] == 1) {
                    ciclos.push_back(atual);
                }
                // Marca todo o caminho percorrido como 2 (processado) para não repetir.
                int limpa = i;
                while (estado[limpa] == 1) {
                    estado[limpa] = 2;
                    limpa = g[limpa];
                }
            }
        }
        // Se houver só 1 ciclo, já é uma gataria única (Saída 0).
        if (ciclos.size() <= 1) {
            printf("0\n");
        } else {
            // Se houver K ciclos, precisamos de K vínculos para uni-los em um grande anel.
            printf("%zu\n", ciclos.size());
            for (size_t i = 0; i < ciclos.size(); i++) {
                // Conecta o fim de um ciclo no início do próximo
                printf("%d %d\n", ciclos[i], ciclos[(i + 1) % ciclos.size()]);
            }
        }
    } 
    // CASO B: Existem raízes (como no Exemplo 1).
    // Precisamos conectar as pontas soltas para que todos entrem no fluxo.
    else {
        // O número de vínculos necessários será igual ao número de raízes.
        printf("%zu\n", raizes.size());
        vector<int> estado(N + 1, 0);
        for (size_t i = 0; i < raizes.size(); i++) {
            int r_atual = raizes[i];
            int r_proxima = raizes[(i + 1) % raizes.size()];
            // Seguimos a trilha da raiz até encontrar onde ela entra em um ciclo.
            int ponteiro = r_atual;
            while (estado[ponteiro] == 0) {
                estado[ponteiro] = 1;
                ponteiro = g[ponteiro];
            }
            
            // Para unificar, pegamos o gato que fecha esse ciclo (predecessor)
            // e forçamos ele a ser leal à próxima raiz, criando um SCC gigante.
            int alvo_ciclo = ponteiro;
            int predecessor = -1;

            // Busca linear simples para achar quem aponta para o alvo_ciclo
            for(int j = 1; j <= N; j++) {
                if(g[j] == alvo_ciclo) {
                    predecessor = j;
                }
            }
            printf("%d %d\n", predecessor, r_proxima);
        }
    }

    return 0;
}