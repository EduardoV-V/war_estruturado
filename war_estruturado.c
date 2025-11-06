#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Estrutura que representa um território do mapa
typedef struct {
    char nome[30];
    char cor[10]; // cor/proprietário (ex: "vermelha", "azul", "neutro")
    int tropas;
} Territorio;

// Declarações das funções (modularização)
void atribuirMissao(char* destino, char* missoes[], int totalMissoes);
int verificarMissao(char* missao, Territorio* mapa, int tamanho);
void exibirMissao(char* missao); // passada por valor (ponteiro para char)
void atacar(Territorio* atacante, Territorio* defensor);
void exibirMapa(Territorio* mapa, int tamanho);
void liberarMemoria(Territorio* mapa, int tamanho, char** missoesJogadores, int numJogadores);

// Implementação

// Sorteia uma missão e copia para destino usando strcpy
// destino deve apontar para memória alocada pelo chamador
void atribuirMissao(char* destino, char* missoes[], int totalMissoes) {
    int idx = rand() % totalMissoes;
    strcpy(destino, missoes[idx]);
}

// Exibe a missão (passagem por valor: recebemos um ponteiro para char mas sem alterar)
void exibirMissao(char* missao) {
    printf("Sua missão: %s\n", missao);
}

// Simula um ataque entre dois territórios
// Valida que os territórios sejam de cores diferentes
void atacar(Territorio* atacante, Territorio* defensor) {
    if (strcmp(atacante->cor, defensor->cor) == 0) {
        printf("Ataque inválido: mesmo proprietário (%s).\n", atacante->cor);
        return;
    }
    if (atacante->tropas <= 0) {
        printf("Ataque inválido: território atacante %s não tem tropas.\n", atacante->nome);
        return;
    }

    int dadoAtq = (rand() % 6) + 1; // 1..6
    int dadoDef = (rand() % 6) + 1; // 1..6
    printf("%s ataca %s (dado: %d vs %d)\n", atacante->nome, defensor->nome, dadoAtq, dadoDef);

    if (dadoAtq > dadoDef) {
        // atacante vence: transfere cor e metade das tropas
        int transferidas = atacante->tropas / 2; // metade (trunca)
        if (transferidas <= 0) transferidas = 1; // garantir movimento mínimo

        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = transferidas;
        atacante->tropas -= transferidas;

        printf("Vencedor: %s. %d tropas movidas para %s. Novo dono de %s: %s (tropas: %d).\n",
               atacante->nome, transferidas, defensor->nome, defensor->nome, defensor->cor, defensor->tropas);
    } else {
        // atacante falha: perde 1 tropa
        atacante->tropas -= 1;
        if (atacante->tropas < 0) atacante->tropas = 0;
        printf("Ataque falhou. %s perde 1 tropa (agora tem %d).\n", atacante->nome, atacante->tropas);
    }
}

// Verifica se a missão foi cumprida. Lógica simples baseada em substrings das missões.
// Retorna 1 se cumprida, 0 caso contrário.
int verificarMissao(char* missao, Territorio* mapa, int tamanho) {
    // Missão 1: "Conquistar 3 territórios seguidos"
    if (strstr(missao, "Conquistar 3 territórios seguidos") != NULL) {
        // Procuramos 3 territórios adjacentes com a mesma cor (adjacência simplificada: índices consecutivos)
        for (int i = 0; i <= tamanho - 3; i++) {
            if (strcmp(mapa[i].cor, "neutro") != 0 &&
                strcmp(mapa[i].cor, mapa[i+1].cor) == 0 &&
                strcmp(mapa[i].cor, mapa[i+2].cor) == 0) {
                return 1;
            }
        }
        return 0;
    }

    // Missão 2: "Eliminar todas as tropas da cor vermelha"
    if (strstr(missao, "Eliminar todas as tropas da cor vermelha") != NULL) {
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "vermelha") == 0 && mapa[i].tropas > 0) return 0;
        }
        return 1;
    }

    // Missão 3: "Controlar 5 territorios"
    if (strstr(missao, "Controlar 5 territorios") != NULL) {
        // verifica se existe alguma cor (diferente de neutro) que controla ao menos 5 territórios
        for (int i = 0; i < tamanho; i++) {
            char corRef[10];
            if (strcmp(mapa[i].cor, "neutro") == 0) continue;
            strcpy(corRef, mapa[i].cor);
            int contador = 0;
            for (int j = 0; j < tamanho; j++) if (strcmp(mapa[j].cor, corRef) == 0) contador++;
            if (contador >= 5) return 1;
        }
        return 0;
    }

    // Missão 4: "Ter o maior exército"
    if (strstr(missao, "Ter o maior exército") != NULL) {
        // Calcula tropas por cor
        // Vamos considerar apenas duas cores principais: vermelha e azul (ou qualquer cor encontrada)
        // Encontrar todas as cores existentes
        int maiorTropas = -1;
        char corMaior[10] = "";

        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "neutro") == 0) continue;
            // calcular tropas desta cor
            int soma = 0;
            for (int j = 0; j < tamanho; j++) if (strcmp(mapa[j].cor, mapa[i].cor) == 0) soma += mapa[j].tropas;
            if (soma > maiorTropas) {
                maiorTropas = soma;
                strcpy(corMaior, mapa[i].cor);
            }
        }
        // Se maiorTropas pertence a alguma cor e é maior que 0, missão cumprida para quem tiver corMaior
        // Como não sabemos qual jogador chama essa função, retornamos 1 se existir qualquer cor com maior exército
        // (mais tarde, podemos adaptar para verificar especificamente a cor do jogador)
        return (maiorTropas > 0) ? 1 : 0;
    }

    // Missão 5: "Conquistar Territorio X" (exemplo: Territorio1)
    if (strstr(missao, "Conquistar Territorio1") != NULL) {
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].nome, "Territorio1") == 0 && strcmp(mapa[i].cor, "vermelha") != 0) {
                // Consideramos que a missão é cumprida quando Territorio1 pertence a qualquer cor diferente de "neutro"
                if (strcmp(mapa[i].cor, "neutro") != 0) return 1;
            }
        }
        return 0;
    }

    // Caso a missão seja desconhecida, retornamos 0 (não cumprida)
    return 0;
}

// Exibe o mapa
void exibirMapa(Territorio* mapa, int tamanho) {
    printf("\nMapa atual:\n");
    printf("%-12s %-10s %-7s\n", "Territorio", "Cor", "Tropas");
    for (int i = 0; i < tamanho; i++) {
        printf("%-12s %-10s %-7d\n", mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}

// Libera memória alocada dinamicamente
void liberarMemoria(Territorio* mapa, int tamanho, char** missoesJogadores, int numJogadores) {
    if (mapa != NULL) free(mapa);
    if (missoesJogadores != NULL) {
        for (int i = 0; i < numJogadores; i++) {
            if (missoesJogadores[i] != NULL) free(missoesJogadores[i]);
        }
        free(missoesJogadores);
    }
}

// Função principal: exemplo de uso e loop de jogo simples
int main() {
    srand((unsigned int)time(NULL));

    // Lista de missões (vetor de strings)
    char* missoes[] = {
        "Conquistar 3 territórios seguidos",
        "Eliminar todas as tropas da cor vermelha",
        "Controlar 5 territorios",
        "Ter o maior exército",
        "Conquistar Territorio1"
    };
    int totalMissoes = sizeof(missoes) / sizeof(missoes[0]);

    int numJogadores = 2;
    char* coresJogadores[] = {"vermelha", "azul"};

    // Aloca missões para cada jogador dinamicamente
    char** missoesJogadores = (char**) malloc(sizeof(char*) * numJogadores);
    if (missoesJogadores == NULL) {
        fprintf(stderr, "Erro de alocação para missoesJogadores\n");
        return 1;
    }
    for (int i = 0; i < numJogadores; i++) {
        missoesJogadores[i] = (char*) malloc(100 * sizeof(char)); // espaço para a descrição
        if (missoesJogadores[i] == NULL) {
            fprintf(stderr, "Erro de alocação para missoesJogadores[%d]\n", i);
            return 1;
        }
        atribuirMissao(missoesJogadores[i], missoes, totalMissoes); // atribuição por referência
    }

    // Cria um mapa de exemplo dinamicamente
    int tamanhoMapa = 8;
    Territorio* mapa = (Territorio*) calloc(tamanhoMapa, sizeof(Territorio));
    if (mapa == NULL) {
        fprintf(stderr, "Erro de alocação para mapa\n");
        liberarMemoria(NULL, 0, missoesJogadores, numJogadores);
        return 1;
    }

    // Inicializa territórios
    for (int i = 0; i < tamanhoMapa; i++) {
        snprintf(mapa[i].nome, sizeof(mapa[i].nome), "Territorio%d", i+1);
        strcpy(mapa[i].cor, "neutro");
        mapa[i].tropas = (rand() % 5) + 1; // 1..5 tropas inicialmente
    }

    // Distribui alguns territórios iniciais para as cores dos jogadores
    // Para simplicidade, damos 2 territórios iniciais para cada jogador
    strcpy(mapa[0].cor, "vermelha"); mapa[0].tropas = 3;
    strcpy(mapa[1].cor, "vermelha"); mapa[1].tropas = 2;
    strcpy(mapa[2].cor, "azul");    mapa[2].tropas = 4;
    strcpy(mapa[3].cor, "azul");    mapa[3].tropas = 2;
    // restantes permanecem neutros

    // Exibe missões aos jogadores apenas uma vez (interface intuitiva)
    for (int i = 0; i < numJogadores; i++) {
        printf("Jogador %d (cor: %s) - ", i+1, coresJogadores[i]);
        exibirMissao(missoesJogadores[i]); // passada por valor (apenas exibição)
    }

    // Loop de jogo simples
    int turno = 0;
    int vencedor = -1;
    int maxTurnos = 50; // limite para parar a simulação

    while (turno < maxTurnos && vencedor == -1) {
        printf("\n--- Turno %d ---\n", turno+1);
        exibirMapa(mapa, tamanhoMapa);

        // Cada jogador realiza uma ação: escolhemos um ataque aleatório válido
        for (int pj = 0; pj < numJogadores; pj++) {
            // tenta encontrar um território do jogador com tropas
            int idxAtq = -1;
            for (int i = 0; i < tamanhoMapa; i++) {
                if (strcmp(mapa[i].cor, coresJogadores[pj]) == 0 && mapa[i].tropas > 0) { idxAtq = i; break; }
            }
            if (idxAtq == -1) {
                printf("Jogador %d não tem territórios com tropas para atacar.\n", pj+1);
                continue;
            }

            // escolhe alvo aleatório que seja de cor diferente
            int idxDef = -1;
            int attempts = 0;
            while (attempts < 10) {
                int cand = rand() % tamanhoMapa;
                if (strcmp(mapa[cand].cor, coresJogadores[pj]) != 0) { idxDef = cand; break; }
                attempts++;
            }
            if (idxDef == -1) {
                printf("Jogador %d não encontrou alvo válido para atacar.\n", pj+1);
                continue;
            }

            atacar(&mapa[idxAtq], &mapa[idxDef]);

            // Após ação, verificar silenciosamente se missão foi cumprida
            if (verificarMissao(missoesJogadores[pj], mapa, tamanhoMapa)) {
                vencedor = pj;
                break;
            }
        }

        turno++;
    }

    if (vencedor != -1) {
        printf("\n=== Jogador %d (cor: %s) cumpriu sua missão! Missão: %s ===\n",
               vencedor+1, coresJogadores[vencedor], missoesJogadores[vencedor]);
    } else {
        printf("\nNenhum jogador cumpriu a missão após %d turnos.\n", maxTurnos);
    }

    // Limpeza de memória
    liberarMemoria(mapa, tamanhoMapa, missoesJogadores, numJogadores);

    return 0;
}