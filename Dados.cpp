// Dados.cpp - Geração de dados e operações de arquivo
#include <stdio.h>
#include <stdlib.h>
#include <chrono>
#include <time.h>
#include <direct.h>

using namespace std::chrono;

// Declaração das funções de ordenação
extern void insertionSort(int* vetor, int tamanho);
extern void selectionSort(int* vetor, int tamanho);
extern void shellSort(int* vetor, int tamanho);
extern void bubbleSort(int* vetor, int tamanho);
extern void mergeSort(int* vetor, int tamanho);
extern void quickSortV1(int* vetor, int tamanho);
extern void quickSortV2(int* vetor, int tamanho);
extern void quickSortV3(int* vetor, int tamanho);
extern void heapSortMin(int* vetor, int tamanho);

// Gera sequências de números baseadas no tipo especificado
int* gerarSequencia(int tipo, int tamanho) {
    int* vetor = (int*)malloc(tamanho * sizeof(int));
    if (vetor == NULL) {
        printf("Erro ao alocar memoria!\n");
        exit(1);
    }
    
    switch(tipo) {
        case 1: // Sequência crescente
            for (int i = 0; i < tamanho; i++) {
                vetor[i] = i + 1;
            }
            break;
        case 2: // Sequência decrescente
            for (int i = 0; i < tamanho; i++) {
                vetor[i] = tamanho - i;
            }
            break;
        case 3: // Sequência aleatória
            srand(time(NULL));
            for (int i = 0; i < tamanho; i++) {
                vetor[i] = rand() % 1000000 + 1;
            }
            break;
        default:
            printf("Tipo invalido!\n");
            free(vetor);
            exit(1);
    }
    
    return vetor;
}

// Retorna o nome do tipo de sequência
const char* obterNomeTipo(int tipo) {
    switch(tipo) {
        case 1: return "Crescente";
        case 2: return "Decrescente";
        case 3: return "Random";
        default: return "Desconhecido";
    }
}

// Retorna o nome do algoritmo de ordenação
const char* obterNomeAlgoritmo(int algoritmo) {
    switch(algoritmo) {
        case 1: return "Insertion Sort";
        case 2: return "Selection Sort";
        case 3: return "Shell Sort";
        case 4: return "Bubble Sort";
        case 5: return "Merge Sort";
        case 6: return "Quick Sort V1";
        case 7: return "Quick Sort V2";
        case 8: return "Quick Sort V3";
        case 9: return "Heap Sort Min";
        default: return "Desconhecido";
    }
}

// Cria a estrutura de diretórios para todos os algoritmos
void criarDiretorios() {
    printf("Criando estrutura de diretorios...\n");
    
    // Criar diretorios para Insertion Sort
    _mkdir("Insertion Sort");
    _mkdir("Insertion Sort\\Arquivos de Entrada");
    _mkdir("Insertion Sort\\Arquivos de Entrada\\Crescente");
    _mkdir("Insertion Sort\\Arquivos de Entrada\\Decrescente");
    _mkdir("Insertion Sort\\Arquivos de Entrada\\Random");
    _mkdir("Insertion Sort\\Arquivos de Saida");
    _mkdir("Insertion Sort\\Arquivos de Saida\\Crescente");
    _mkdir("Insertion Sort\\Arquivos de Saida\\Decrescente");
    _mkdir("Insertion Sort\\Arquivos de Saida\\Random");
    _mkdir("Insertion Sort\\Arquivos de Tempo");
    _mkdir("Insertion Sort\\Arquivos de Tempo\\Crescente");
    _mkdir("Insertion Sort\\Arquivos de Tempo\\Decrescente");
    _mkdir("Insertion Sort\\Arquivos de Tempo\\Random");
    
    // Criar diretorios para Selection Sort
    _mkdir("Selection Sort");
    _mkdir("Selection Sort\\Arquivos de Entrada");
    _mkdir("Selection Sort\\Arquivos de Entrada\\Crescente");
    _mkdir("Selection Sort\\Arquivos de Entrada\\Decrescente");
    _mkdir("Selection Sort\\Arquivos de Entrada\\Random");
    _mkdir("Selection Sort\\Arquivos de Saida");
    _mkdir("Selection Sort\\Arquivos de Saida\\Crescente");
    _mkdir("Selection Sort\\Arquivos de Saida\\Decrescente");
    _mkdir("Selection Sort\\Arquivos de Saida\\Random");
    _mkdir("Selection Sort\\Arquivos de Tempo");
    _mkdir("Selection Sort\\Arquivos de Tempo\\Crescente");
    _mkdir("Selection Sort\\Arquivos de Tempo\\Decrescente");
    _mkdir("Selection Sort\\Arquivos de Tempo\\Random");
    
    // Criar diretorios para Shell Sort
    _mkdir("Shell Sort");
    _mkdir("Shell Sort\\Arquivos de Entrada");
    _mkdir("Shell Sort\\Arquivos de Entrada\\Crescente");
    _mkdir("Shell Sort\\Arquivos de Entrada\\Decrescente");
    _mkdir("Shell Sort\\Arquivos de Entrada\\Random");
    _mkdir("Shell Sort\\Arquivos de Saida");
    _mkdir("Shell Sort\\Arquivos de Saida\\Crescente");
    _mkdir("Shell Sort\\Arquivos de Saida\\Decrescente");
    _mkdir("Shell Sort\\Arquivos de Saida\\Random");
    _mkdir("Shell Sort\\Arquivos de Tempo");
    _mkdir("Shell Sort\\Arquivos de Tempo\\Crescente");
    _mkdir("Shell Sort\\Arquivos de Tempo\\Decrescente");
    _mkdir("Shell Sort\\Arquivos de Tempo\\Random");
    
    // Criar diretorios para Bubble Sort
    _mkdir("Bubble Sort");
    _mkdir("Bubble Sort\\Arquivos de Entrada");
    _mkdir("Bubble Sort\\Arquivos de Entrada\\Crescente");
    _mkdir("Bubble Sort\\Arquivos de Entrada\\Decrescente");
    _mkdir("Bubble Sort\\Arquivos de Entrada\\Random");
    _mkdir("Bubble Sort\\Arquivos de Saida");
    _mkdir("Bubble Sort\\Arquivos de Saida\\Crescente");
    _mkdir("Bubble Sort\\Arquivos de Saida\\Decrescente");
    _mkdir("Bubble Sort\\Arquivos de Saida\\Random");
    _mkdir("Bubble Sort\\Arquivos de Tempo");
    _mkdir("Bubble Sort\\Arquivos de Tempo\\Crescente");
    _mkdir("Bubble Sort\\Arquivos de Tempo\\Decrescente");
    _mkdir("Bubble Sort\\Arquivos de Tempo\\Random");
    
    // Criar diretorios para Merge Sort
    _mkdir("Merge Sort");
    _mkdir("Merge Sort\\Arquivos de Entrada");
    _mkdir("Merge Sort\\Arquivos de Entrada\\Crescente");
    _mkdir("Merge Sort\\Arquivos de Entrada\\Decrescente");
    _mkdir("Merge Sort\\Arquivos de Entrada\\Random");
    _mkdir("Merge Sort\\Arquivos de Saida");
    _mkdir("Merge Sort\\Arquivos de Saida\\Crescente");
    _mkdir("Merge Sort\\Arquivos de Saida\\Decrescente");
    _mkdir("Merge Sort\\Arquivos de Saida\\Random");
    _mkdir("Merge Sort\\Arquivos de Tempo");
    _mkdir("Merge Sort\\Arquivos de Tempo\\Crescente");
    _mkdir("Merge Sort\\Arquivos de Tempo\\Decrescente");
    _mkdir("Merge Sort\\Arquivos de Tempo\\Random");
    
    // Criar diretorios para Quick Sort V1
    _mkdir("Quick Sort V1");
    _mkdir("Quick Sort V1\\Arquivos de Entrada");
    _mkdir("Quick Sort V1\\Arquivos de Entrada\\Crescente");
    _mkdir("Quick Sort V1\\Arquivos de Entrada\\Decrescente");
    _mkdir("Quick Sort V1\\Arquivos de Entrada\\Random");
    _mkdir("Quick Sort V1\\Arquivos de Saida");
    _mkdir("Quick Sort V1\\Arquivos de Saida\\Crescente");
    _mkdir("Quick Sort V1\\Arquivos de Saida\\Decrescente");
    _mkdir("Quick Sort V1\\Arquivos de Saida\\Random");
    _mkdir("Quick Sort V1\\Arquivos de Tempo");
    _mkdir("Quick Sort V1\\Arquivos de Tempo\\Crescente");
    _mkdir("Quick Sort V1\\Arquivos de Tempo\\Decrescente");
    _mkdir("Quick Sort V1\\Arquivos de Tempo\\Random");
    
    // Criar diretorios para Quick Sort V2
    _mkdir("Quick Sort V2");
    _mkdir("Quick Sort V2\\Arquivos de Entrada");
    _mkdir("Quick Sort V2\\Arquivos de Entrada\\Crescente");
    _mkdir("Quick Sort V2\\Arquivos de Entrada\\Decrescente");
    _mkdir("Quick Sort V2\\Arquivos de Entrada\\Random");
    _mkdir("Quick Sort V2\\Arquivos de Saida");
    _mkdir("Quick Sort V2\\Arquivos de Saida\\Crescente");
    _mkdir("Quick Sort V2\\Arquivos de Saida\\Decrescente");
    _mkdir("Quick Sort V2\\Arquivos de Saida\\Random");
    _mkdir("Quick Sort V2\\Arquivos de Tempo");
    _mkdir("Quick Sort V2\\Arquivos de Tempo\\Crescente");
    _mkdir("Quick Sort V2\\Arquivos de Tempo\\Decrescente");
    _mkdir("Quick Sort V2\\Arquivos de Tempo\\Random");
    
    // Criar diretorios para Quick Sort V3
    _mkdir("Quick Sort V3");
    _mkdir("Quick Sort V3\\Arquivos de Entrada");
    _mkdir("Quick Sort V3\\Arquivos de Entrada\\Crescente");
    _mkdir("Quick Sort V3\\Arquivos de Entrada\\Decrescente");
    _mkdir("Quick Sort V3\\Arquivos de Entrada\\Random");
    _mkdir("Quick Sort V3\\Arquivos de Saida");
    _mkdir("Quick Sort V3\\Arquivos de Saida\\Crescente");
    _mkdir("Quick Sort V3\\Arquivos de Saida\\Decrescente");
    _mkdir("Quick Sort V3\\Arquivos de Saida\\Random");
    _mkdir("Quick Sort V3\\Arquivos de Tempo");
    _mkdir("Quick Sort V3\\Arquivos de Tempo\\Crescente");
    _mkdir("Quick Sort V3\\Arquivos de Tempo\\Decrescente");
    _mkdir("Quick Sort V3\\Arquivos de Tempo\\Random");
    
    // Criar diretorios para Heap Sort Min
    _mkdir("Heap Sort Min");
    _mkdir("Heap Sort Min\\Arquivos de Entrada");
    _mkdir("Heap Sort Min\\Arquivos de Entrada\\Crescente");
    _mkdir("Heap Sort Min\\Arquivos de Entrada\\Decrescente");
    _mkdir("Heap Sort Min\\Arquivos de Entrada\\Random");
    _mkdir("Heap Sort Min\\Arquivos de Saida");
    _mkdir("Heap Sort Min\\Arquivos de Saida\\Crescente");
    _mkdir("Heap Sort Min\\Arquivos de Saida\\Decrescente");
    _mkdir("Heap Sort Min\\Arquivos de Saida\\Random");
    _mkdir("Heap Sort Min\\Arquivos de Tempo");
    _mkdir("Heap Sort Min\\Arquivos de Tempo\\Crescente");
    _mkdir("Heap Sort Min\\Arquivos de Tempo\\Decrescente");
    _mkdir("Heap Sort Min\\Arquivos de Tempo\\Random");
    
    printf("Diretorios criados com sucesso!\n");
}

// Funcao para salvar entrada
void salvarEntrada(int algoritmo, int tipo, int tamanho, int* vetor) {
    char nomeArquivo[256];
    const char* tipoNome = obterNomeTipo(tipo);
    const char* algoritmoNome = obterNomeAlgoritmo(algoritmo);
    
    sprintf(nomeArquivo, "%s\\Arquivos de Entrada\\%s\\Entrada%s%d.txt", 
            algoritmoNome, tipoNome, tipoNome, tamanho);
    
    FILE* arquivo = fopen(nomeArquivo, "w");
    if (arquivo == NULL) {
        printf("Erro ao criar arquivo de entrada: %s\n", nomeArquivo);
        return;
    }
    
    fprintf(arquivo, "%d\n", tamanho); for (int i = 0; i < tamanho; i++) { fprintf(arquivo, "%d\n", vetor[i]);
    }
    
    fclose(arquivo);
    printf("Arquivo de entrada salvo: %s\n", nomeArquivo);
}

// Funcao para salvar tempo
void salvarTempo(int algoritmo, int tipo, int tamanho, double tempo) {
    char nomeArquivo[256];
    const char* tipoNome = obterNomeTipo(tipo);
    const char* algoritmoNome = obterNomeAlgoritmo(algoritmo);
    
    sprintf(nomeArquivo, "%s\\Arquivos de Tempo\\%s\\Tempo%s%d.txt", 
            algoritmoNome, tipoNome, tipoNome, tamanho);
    
    FILE* arquivo = fopen(nomeArquivo, "w");
    if (arquivo == NULL) {
        printf("Erro ao criar arquivo de tempo: %s\n", nomeArquivo);
        return;
    }
    
    fprintf(arquivo, "%d\n", tamanho);
    fprintf(arquivo, "%.9f segundos\n", tempo);
    
    fclose(arquivo);
    printf("Arquivo de tempo salvo: %s (%.9f segundos)\n", nomeArquivo, tempo);
}

// Funcao para salvar saida
void salvarSaida(int algoritmo, int tipo, int tamanho, int* vetor) {
    char nomeArquivo[256];
    const char* tipoNome = obterNomeTipo(tipo);
    const char* algoritmoNome = obterNomeAlgoritmo(algoritmo);
    
    sprintf(nomeArquivo, "%s\\Arquivos de Saida\\%s\\Saida%s%d.txt", 
            algoritmoNome, tipoNome, tipoNome, tamanho);
    
    FILE* arquivo = fopen(nomeArquivo, "w");
    if (arquivo == NULL) {
        printf("Erro ao criar arquivo de saida: %s\n", nomeArquivo);
        return;
    }
    
    fprintf(arquivo, "%d\n", tamanho);
    for (int i = 0; i < tamanho; i++) {
        fprintf(arquivo, "%d\n", vetor[i]);
    }
    
    fclose(arquivo);
    printf("Arquivo de saida salvo: %s\n", nomeArquivo);
}

// Funcao principal de operacoes
void operacoes(int algoritmo, int tipo, int tamanho) {
    double tempoGasto;
    int* vetor = gerarSequencia(tipo, tamanho);
    
    salvarEntrada(algoritmo, tipo, tamanho, vetor);
    
    auto inicio_sort = high_resolution_clock::now();
    
    // Selecionar algoritmo
    if (algoritmo == 1) {
        insertionSort(vetor, tamanho);
    } else if (algoritmo == 2) {
        selectionSort(vetor, tamanho);
    } else if (algoritmo == 3) {
        shellSort(vetor, tamanho);
    } else if (algoritmo == 4) {
        bubbleSort(vetor, tamanho);
    } else if (algoritmo == 5) {
        mergeSort(vetor, tamanho);
    } else if (algoritmo == 6) {
        quickSortV1(vetor, tamanho);
    } else if (algoritmo == 7) {
        quickSortV2(vetor, tamanho);
    } else if (algoritmo == 8) {
        quickSortV3(vetor, tamanho);
    } else if (algoritmo == 9) {
        heapSortMin(vetor, tamanho);
    }
    
    auto fim_sort = high_resolution_clock::now();
    
    // Calcula diferenca de tempo em segundos
    auto duracao = duration_cast<nanoseconds>(fim_sort - inicio_sort);
    tempoGasto = duracao.count() / 1000000000.0;
    
    salvarTempo(algoritmo, tipo, tamanho, tempoGasto);
    salvarSaida(algoritmo, tipo, tamanho, vetor);
    
    free(vetor);
}