// Algorithm.cpp - Implementação dos algoritmos de ordenação
#include <stdio.h>
#include <stdlib.h>

// Insertion Sort - Ordenação por inserção
void insertionSort(int* vetor, int tamanho) {
    int i, j, chave;
    for (i = 1; i < tamanho; i++) {
        chave = vetor[i];
        j = i - 1;
        // Move elementos maiores que a chave uma posição à frente
        while (j >= 0 && vetor[j] > chave) {
            vetor[j + 1] = vetor[j];
            j--;
        }
        vetor[j + 1] = chave;
    }
}

// Selection Sort - Ordenação por seleção
void selectionSort(int* vetor, int tamanho) {
    int i, j, minIdx, temp;
    for (i = 0; i < tamanho - 1; i++) {
        minIdx = i;
        // Encontra o menor elemento no resto do vetor
        for (j = i + 1; j < tamanho; j++) {
            if (vetor[j] < vetor[minIdx]) {
                minIdx = j;
            }
        }
        // Troca o menor elemento com o elemento atual
        temp = vetor[minIdx];
        vetor[minIdx] = vetor[i];
        vetor[i] = temp;
    }
}

// Shell Sort - Ordenação por incrementos decrescentes
void shellSort(int* vetor, int tamanho) {
    int gap, i, j, temp;
    
    // Começa com gap grande e reduz pela metade a cada iteração
    for (gap = tamanho / 2; gap > 0; gap /= 2) {
        // Aplica insertion sort para elementos separados por gap
        for (i = gap; i < tamanho; i++) {
            temp = vetor[i];
            
            // Move elementos maiores que temp uma posição à frente
            for (j = i; j >= gap && vetor[j - gap] > temp; j -= gap) {
                vetor[j] = vetor[j - gap];
            }
            
            vetor[j] = temp;
        }
    }
}

// Bubble Sort - Ordenação por bolha
void bubbleSort(int* vetor, int tamanho) {
    int i, j, temp;
    for (i = 0; i < tamanho - 1; i++) {
        for (j = 0; j < tamanho - i - 1; j++) {
            if (vetor[j] > vetor[j + 1]) {
                // Troca elementos adjacentes se estão na ordem errada
                temp = vetor[j];
                vetor[j] = vetor[j + 1];
                vetor[j + 1] = temp;
            }
        }
    }
}

// Função auxiliar para Merge Sort - Mescla dois subarrays
void merge(int* vetor, int esquerda, int meio, int direita) {
    int n1 = meio - esquerda + 1;
    int n2 = direita - meio;
    
    // Cria arrays temporários
    int* L = (int*)malloc(n1 * sizeof(int));
    int* R = (int*)malloc(n2 * sizeof(int));
    
    // Copia dados para os arrays temporários
    for (int i = 0; i < n1; i++)
        L[i] = vetor[esquerda + i];
    for (int j = 0; j < n2; j++)
        R[j] = vetor[meio + 1 + j];
    
    // Mescla os arrays temporários de volta no vetor original
    int i = 0, j = 0, k = esquerda;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            vetor[k] = L[i];
            i++;
        } else {
            vetor[k] = R[j];
            j++;
        }
        k++;
    }
    
    // Copia elementos restantes de L[], se houver
    while (i < n1) {
        vetor[k] = L[i];
        i++;
        k++;
    }
    
    // Copia elementos restantes de R[], se houver
    while (j < n2) {
        vetor[k] = R[j];
        j++;
        k++;
    }
    
    free(L);
    free(R);
}

// Função auxiliar recursiva para Merge Sort
void mergeSortRecursivo(int* vetor, int esquerda, int direita) {
    if (esquerda < direita) {
        int meio = esquerda + (direita - esquerda) / 2;
        
        // Ordena primeira e segunda metades
        mergeSortRecursivo(vetor, esquerda, meio);
        mergeSortRecursivo(vetor, meio + 1, direita);
        
        // Mescla as metades ordenadas
        merge(vetor, esquerda, meio, direita);
    }
}

// Merge Sort - Ordenação por intercalação
void mergeSort(int* vetor, int tamanho) {
    if (tamanho > 1) {
        mergeSortRecursivo(vetor, 0, tamanho - 1);
    }
}

// Quick Sort - Versão iterativa com pilha estática para evitar overflow
void quickSort(int* vetor, int tamanho) {
    if (tamanho <= 1) return;
    
    // Pilha estática para armazenar índices (tamanho suficiente para qualquer caso)
    int pilha[100];
    int topo = -1;
    
    // Empilha valores iniciais
    pilha[++topo] = 0;
    pilha[++topo] = tamanho - 1;
    
    // Continua desempilhando enquanto houver elementos
    while (topo >= 0) {
        // Desempilha alto e baixo
        int alto = pilha[topo--];
        int baixo = pilha[topo--];
        
        if (baixo < alto) {
            // Particionamento usando o elemento do meio como pivô
            int meio = baixo + (alto - baixo) / 2;
            int pivo = vetor[meio];
            
            // Move o pivô para o final temporariamente
            int temp = vetor[meio];
            vetor[meio] = vetor[alto];
            vetor[alto] = temp;
            
            // Particionamento
            int i = baixo - 1;
            for (int j = baixo; j < alto; j++) {
                if (vetor[j] <= pivo) {
                    i++;
                    temp = vetor[i];
                    vetor[i] = vetor[j];
                    vetor[j] = temp;
                }
            }
            
            // Coloca o pivô na posição correta
            temp = vetor[i + 1];
            vetor[i + 1] = vetor[alto];
            vetor[alto] = temp;
            
            int pi = i + 1;
            
            // Empilha a menor partição primeiro para otimizar uso da pilha
            if (pi - baixo < alto - pi) {
                // Empilha a partição maior primeiro
                if (pi + 1 < alto) {
                    pilha[++topo] = pi + 1;
                    pilha[++topo] = alto;
                }
                // Empilha a partição menor depois
                if (baixo < pi - 1) {
                    pilha[++topo] = baixo;
                    pilha[++topo] = pi - 1;
                }
            } else {
                // Empilha a partição maior primeiro
                if (baixo < pi - 1) {
                    pilha[++topo] = baixo;
                    pilha[++topo] = pi - 1;
                }
                // Empilha a partição menor depois
                if (pi + 1 < alto) {
                    pilha[++topo] = pi + 1;
                    pilha[++topo] = alto;
                }
            }
        }
    }
}
