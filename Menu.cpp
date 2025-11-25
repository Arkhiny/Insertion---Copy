// Menu.cpp - Funções de interface do menu
#include <stdio.h>

// Declaração de funções externas
extern int* gerarSequencia(int tipo, int tamanho);
extern const char* obterNomeTipo(int tipo);
extern const char* obterNomeAlgoritmo(int algoritmo);
extern void criarDiretorios();
extern void operacoes(int algoritmo, int tipo, int tamanho);

// Lê opção do usuário com validação de entrada
int lerOpcao() {
    int opcao;
    char buffer[100];
    
    if (fgets(buffer, sizeof(buffer), stdin)) {
        if (sscanf(buffer, "%d", &opcao) == 1) {
            return opcao;
        }
    }
    return -1;
}

// Funcao para exibir menu principal
void exibirMenuPrincipal() {
    printf("\n===============================================\n");
    printf("         ALGORITMOS DE ORDENACAO\n");
    printf("===============================================\n");
    printf("1. INSERTION SORT\n");
    printf("2. SELECTION SORT\n");
    printf("3. SHELL SORT\n");
    printf("4. BUBBLE SORT\n");
    printf("5. MERGE SORT\n");
    printf("6. QUICK SORT V1 (Pivo no Inicio)\n");
    printf("7. QUICK SORT V2 (Mediana de 3)\n");
    printf("8. QUICK SORT V3 (Pivo Aleatorio)\n");
    printf("9. HEAP SORT MIN\n");
    printf("10. SAIR\n");
    printf("===============================================\n");
    printf("Escolha um algoritmo: ");
}

// Funcao para exibir menu de tipos
void exibirMenuTipos() {
    printf("\n=== TIPOS DE SEQUENCIA ===\n");
    printf("1. CRESCENTE\n");
    printf("2. DECRESCENTE\n");
    printf("3. RANDOM\n");
    printf("4. TODOS OS TIPOS\n");
    printf("=========================\n");
    printf("Escolha o tipo: ");
}

// Funcao para exibir menu de tamanhos
void exibirMenuTamanhos() {
    printf("\n=== TAMANHOS DISPONIVEIS ===\n");
    printf("1. 10 elementos\n");
    printf("2. 100 elementos\n");
    printf("3. 1.000 elementos\n");
    printf("4. 10.000 elementos\n");
    printf("5. 100.000 elementos\n");
    printf("6. 1.000.000 elementos\n");
    printf("7. TODOS OS TAMANHOS\n");
    printf("=============================\n");
    printf("Escolha o tamanho: ");
}

// Funcao para executar teste especifico
void executarTesteEspecifico(int algoritmo, int tipo, int tamanho) {
    printf("\n=== Executando: %s - %s - %d elementos ===\n", 
           obterNomeAlgoritmo(algoritmo), obterNomeTipo(tipo), tamanho);
    
    // Criar diretorios automaticamente
    criarDiretorios();
    
    operacoes(algoritmo, tipo, tamanho);
    
    printf("Teste concluido!\n");
}

// Funcao para executar todos os tamanhos para um algoritmo e tipo
void executarTodosTamanhos(int algoritmo, int tipo) {
    int tamanhos[] = {10, 100, 1000, 10000, 100000, 1000000};
    int numTamanhos = sizeof(tamanhos) / sizeof(tamanhos[0]);
    
    printf("\n=== Executando: %s - %s - TODOS OS TAMANHOS ===\n", 
           obterNomeAlgoritmo(algoritmo), obterNomeTipo(tipo));
    
    // Criar diretorios automaticamente
    criarDiretorios();
    
    for (int i = 0; i < numTamanhos; i++) {
        printf("\nProcessando tamanho: %d elementos\n", tamanhos[i]);
        operacoes(algoritmo, tipo, tamanhos[i]);
    }
    
    printf("Todos os tamanhos processados para %s - %s!\n", 
           obterNomeAlgoritmo(algoritmo), obterNomeTipo(tipo));
}

// Funcao para executar todos os tipos para um algoritmo
void executarTodosTipos(int algoritmo) {
    printf("\n=== Executando: %s - TODOS OS TIPOS ===\n", 
           obterNomeAlgoritmo(algoritmo));
    
    // Criar diretorios automaticamente
    criarDiretorios();
    
    for (int tipo = 1; tipo <= 3; tipo++) {
        printf("\n=== Processando tipo: %s ===\n", obterNomeTipo(tipo));
        executarTodosTamanhos(algoritmo, tipo);
    }
    
    printf("Todos os tipos processados para %s!\n", obterNomeAlgoritmo(algoritmo));
}

// Funcao para processar selecao de tamanho
void processarSelecaoTamanho(int algoritmo, int tipo) {
    int opcaoTamanho;
    int tamanhos[] = {10, 100, 1000, 10000, 100000, 1000000};
    
    exibirMenuTamanhos();
    opcaoTamanho = lerOpcao();
    
    if (opcaoTamanho >= 1 && opcaoTamanho <= 6) {
        int tamanho = tamanhos[opcaoTamanho - 1];
        executarTesteEspecifico(algoritmo, tipo, tamanho);
    } else if (opcaoTamanho == 7) {
        executarTodosTamanhos(algoritmo, tipo);
    } else {
        printf("Opcao invalida!\n");
    }
}

// Funcao para processar selecao de tipo
void processarSelecaoTipo(int algoritmo) {
    int tipo;
    
    exibirMenuTipos();
    tipo = lerOpcao();
    
    if (tipo >= 1 && tipo <= 3) {
        processarSelecaoTamanho(algoritmo, tipo);
    } else if (tipo == 4) {
        executarTodosTipos(algoritmo);
    } else {
        printf("Opcao invalida!\n");
    }
}