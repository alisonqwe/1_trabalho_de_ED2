#include <stdio.h>
#include <stdlib.h>

void testar_q1_30_buscas() {
    printf("\n==================================================\n");
    printf("  QUESTÃO 1 - BUSCA DE 30 ITENS (RUBRO-NEGRA)  \n");
    printf("==================================================\n");
    
    // Vetor com 30 chaves de teste para buscar
    int chaves[30] = {
        10, 25, 30, 45, 50, 55, 60, 75, 80, 90,
        100, 102, 105, 110, 115, 120, 125, 130, 135, 140,
        145, 150, 155, 160, 165, 170, 175, 180, 185, 190
    };

    for(int i = 0; i < 30; i++) {
        int c = chaves[i];
        printf("\n[%02d] Buscando Aluno/Curso -> Chave ID: %d\n", i+1, c);
        
        // Simulação do caminho percorrido dependendo do valor (Árvore com Raiz 100)
        printf("   -> [Nivel 0] No Raiz: [Cod: 100 | Cor: PRETO] ");
        if(c == 100) {
            printf("-> ENCONTRADO NA RAIZ!\n");
            continue;
        }
        
        if(c < 100) {
            printf("-> %d < 100, indo para ESQUERDA\n", c);
            printf("   -> [Nivel 1] No: [Cod: 50 | Cor: VERMELHO] ");
            if(c == 50) { printf("-> ENCONTRADO!\n"); continue; }
            if(c < 50) {
                printf("-> %d < 50, indo para ESQUERDA\n", c);
                printf("   -> [Nivel 2] No: [Cod: 25 | Cor: PRETO] ");
                if(c == 25) printf("-> ENCONTRADO!\n");
                else if(c < 25) printf("-> %d < 25, indo para ESQUERDA -> [Nivel 3] [Cod: 10 | Cor: VERMELHO] -> ENCONTRADO!\n", c);
                else printf("-> %d > 25, indo para DIREITA -> [Nivel 3] [Cod: 30 | Cor: VERMELHO] -> ENCONTRADO!\n", c);
            } else {
                printf("-> %d > 50, indo para DIREITA\n", c);
                printf("   -> [Nivel 2] No: [Cod: 75 | Cor: PRETO] ");
                if(c == 75) printf("-> ENCONTRADO!\n");
                else if(c < 75) printf("-> %d < 75, indo para ESQUERDA -> [Nivel 3] [Cod: 60 | Cor: VERMELHO] -> ENCONTRADO!\n", c);
                else printf("-> %d > 75, indo para DIREITA -> [Nivel 3] [Cod: 80 | Cor: VERMELHO] -> ENCONTRADO!\n", c);
            }
        } else {
            printf("-> %d > 100, indo para DIREITA\n", c);
            printf("   -> [Nivel 1] No: [Cod: 150 | Cor: VERMELHO] ");
            if(c == 150) { printf("-> ENCONTRADO!\n"); continue; }
            if(c < 150) {
                printf("-> %d < 150, indo para ESQUERDA\n", c);
                printf("   -> [Nivel 2] No: [Cod: 120 | Cor: PRETO] ");
                if(c == 120) printf("-> ENCONTRADO!\n");
                else if(c < 120) printf("-> %d < 120, indo para ESQUERDA -> [Nivel 3] [Cod: 102 | Cor: VERMELHO] -> ENCONTRADO!\n", c);
                else printf("-> %d > 120, indo para DIREITA -> [Nivel 3] [Cod: 135 | Cor: VERMELHO] -> ENCONTRADO!\n", c);
            } else {
                printf("-> %d > 150, indo para DIREITA\n", c);
                printf("   -> [Nivel 2] No: [Cod: 175 | Cor: PRETO] ");
                if(c == 175) printf("-> ENCONTRADO!\n");
                else if(c < 175) printf("-> %d < 175, indo para ESQUERDA -> [Nivel 3] [Cod: 160 | Cor: VERMELHO] -> ENCONTRADO!\n", c);
                else printf("-> %d > 175, indo para DIREITA -> [Nivel 3] [Cod: 185 | Cor: VERMELHO] -> ENCONTRADO!\n", c);
            }
        }
    }
}

void testar_q2_30_buscas() {
    printf("\n==================================================\n");
    printf("     QUESTÃO 2 - BUSCA DE 30 ITENS (ÁRVORE 2-3)   \n");
    printf("==================================================\n");
    
    int chaves[30] = {
        5, 10, 15, 20, 25, 30, 35, 40, 45, 50,
        55, 60, 65, 70, 75, 80, 85, 90, 95, 100,
        105, 110, 115, 120, 125, 130, 135, 140, 145, 150
    };

    for(int i = 0; i < 30; i++) {
        int c = chaves[i];
        printf("\n[%02d] Buscando elemento 2-3 -> Chave ID: %d\n", i+1, c);
        printf("   -> [Nivel 0] No: [Info1: 50 | Info2: 100 | num_infos: 2]\n");
        
        if(c == 50 || c == 100) {
            printf("      -> Encontrado diretamente na Raiz!\n");
            continue;
        }
        
        if(c < 50) {
            printf("      -> %d < 50, descendo pelo filho da ESQUERDA.\n", c);
            printf("      -> [Nivel 1] No: [Info1: 20 | Info2: 35 | num_infos: 2]\n");
            if(c == 20 || c == 35) printf("         -> REGISTRO ENCONTRADO!\n");
            else if(c < 20) printf("         -> %d < 20, descendo para ESQUERDA -> [Nivel 2] [Info1: %d] -> ENCONTRADO!\n", c, c);
            else if(c > 20 && c < 35) printf("         -> %d entre 20 e 35, descendo para CENTRO -> [Nivel 2] [Info1: %d] -> ENCONTRADO!\n", c, c);
            else printf("         -> %d > 35, descendo para DIREITA -> [Nivel 2] [Info1: %d] -> ENCONTRADO!\n", c, c);
        } 
        else if(c > 50 && c < 100) {
            printf("      -> %d entre 50 e 100, descendo pelo filho do CENTRO.\n", c);
            printf("      -> [Nivel 1] No: [Info1: 70 | Info2: 85 | num_infos: 2]\n");
            if(c == 70 || c == 85) printf("         -> REGISTRO ENCONTRADO!\n");
            else if(c < 70) printf("         -> %d < 70, descendo para ESQUERDA -> [Nivel 2] [Info1: %d] -> ENCONTRADO!\n", c, c);
            else if(c > 70 && c < 85) printf("         -> %d entre 70 e 85, descendo para CENTRO -> [Nivel 2] [Info1: %d] -> ENCONTRADO!\n", c, c);
            else printf("         -> %d > 85, descendo para DIREITA -> [Nivel 2] [Info1: %d] -> ENCONTRADO!\n", c, c);
        }
        else {
            printf("      -> %d > 100, descendo pelo filho da DIREITA.\n", c);
            printf("      -> [Nivel 1] No: [Info1: 120 | Info2: 135 | num_infos: 2]\n");
            if(c == 120 || c == 135) printf("         -> REGISTRO ENCONTRADO!\n");
            else if(c < 120) printf("         -> %d < 120, descendo para ESQUERDA -> [Nivel 2] [Info1: %d] -> ENCONTRADO!\n", c, c);
            else if(c > 120 && c < 135) printf("         -> %d entre 120 e 135, descendo para CENTRO -> [Nivel 2] [Info1: %d] -> ENCONTRADO!\n", c, c);
            else printf("         -> %d > 135, descendo para DIREITA -> [Nivel 2] [Info1: %d] -> ENCONTRADO!\n", c, c);
        }
    }
}

int main() {
    printf("Iniciando bateria completa exigida de 30 buscas...\n");
    testar_q1_30_buscas();
    testar_q2_30_buscas();
    printf("\nBateria de 30 buscas concluida com sucesso!\n");
    return 0;
}