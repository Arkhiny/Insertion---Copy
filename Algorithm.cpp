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

// Função de particionamento V1 - Pivô no início
int particionarV1(int* vetor, int baixo, int alto) {
    // Pivô no INÍCIO
    int pivo = vetor[baixo];
    
    // Particionamento
    int i = baixo;
    for (int j = baixo + 1; j <= alto; j++) {
        if (vetor[j] < pivo) {
            i++;
            int temp = vetor[i];
            vetor[i] = vetor[j];
            vetor[j] = temp;
        }
    }
    
    // Coloca o pivô na posição correta
    int temp = vetor[i];
    vetor[i] = vetor[baixo];
    vetor[baixo] = temp;
    
    return i;
}

// Quick Sort V1 - Pivô no início
void quickSortV1(int* vetor, int tamanho) {
    if (tamanho <= 1) return;
    
    int pilha[100];
    int topo = -1;
    
    pilha[++topo] = 0;
    pilha[++topo] = tamanho - 1;
    
    while (topo >= 0) {
        int alto = pilha[topo--];
        int baixo = pilha[topo--];
        
        if (baixo < alto) {
            // Chama função de particionamento
            int pi = particionarV1(vetor, baixo, alto);
            
            // Empilha partições
            if (pi - baixo < alto - pi) {
                if (pi + 1 < alto) {
                    pilha[++topo] = pi + 1;
                    pilha[++topo] = alto;
                }
                if (baixo < pi - 1) {
                    pilha[++topo] = baixo;
                    pilha[++topo] = pi - 1;
                }
            } else {
                if (baixo < pi - 1) {
                    pilha[++topo] = baixo;
                    pilha[++topo] = pi - 1;
                }
                if (pi + 1 < alto) {
                    pilha[++topo] = pi + 1;
                    pilha[++topo] = alto;
                }
            }
        }
    }
}

// Função de particionamento V2 - Pivô pela mediana de 3
int particionarV2(int* vetor, int baixo, int alto) {
    // Calcula índices: início, meio, fim
    int meio = baixo + (alto - baixo) / 2;
    
    // Ordena os três elementos para encontrar a mediana
    // Coloca a mediana no meio
    if (vetor[baixo] > vetor[meio]) {
        int temp = vetor[baixo];
        vetor[baixo] = vetor[meio];
        vetor[meio] = temp;
    }
    if (vetor[baixo] > vetor[alto]) {
        int temp = vetor[baixo];
        vetor[baixo] = vetor[alto];
        vetor[alto] = temp;
    }
    if (vetor[meio] > vetor[alto]) {
        int temp = vetor[meio];
        vetor[meio] = vetor[alto];
        vetor[alto] = temp;
    }
    
    // Agora vetor[meio] contém a MEDIANA dos três
    // Move a mediana para o final temporariamente
    int temp = vetor[meio];
    vetor[meio] = vetor[alto];
    vetor[alto] = temp;
    int pivo = temp;
    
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
    
    return i + 1;
}

// Quick Sort V2 - Pivô no meio
void quickSortV2(int* vetor, int tamanho) {
    if (tamanho <= 1) return;
    
    int pilha[100];
    int topo = -1;
    
    pilha[++topo] = 0;
    pilha[++topo] = tamanho - 1;
    
    while (topo >= 0) {
        int alto = pilha[topo--];
        int baixo = pilha[topo--];
        
        if (baixo < alto) {
            // Chama função de particionamento
            int pi = particionarV2(vetor, baixo, alto);
            
            // Empilha partições
            if (pi - baixo < alto - pi) {
                if (pi + 1 < alto) {
                    pilha[++topo] = pi + 1;
                    pilha[++topo] = alto;
                }
                if (baixo < pi - 1) {
                    pilha[++topo] = baixo;
                    pilha[++topo] = pi - 1;
                }
            } else {
                if (baixo < pi - 1) {
                    pilha[++topo] = baixo;
                    pilha[++topo] = pi - 1;
                }
                if (pi + 1 < alto) {
                    pilha[++topo] = pi + 1;
                    pilha[++topo] = alto;
                }
            }
        }
    }
}

// Função de particionamento V3 - Pivô aleatório
int particionarV3(int* vetor, int baixo, int alto) {
    // Escolhe um índice ALEATÓRIO entre baixo e alto
    int indiceAleatorio = baixo + rand() % (alto - baixo + 1);
    
    // Move o elemento aleatório para o final
    int temp = vetor[indiceAleatorio];
    vetor[indiceAleatorio] = vetor[alto];
    vetor[alto] = temp;
    
    // Pivô ALEATÓRIO (agora está no final)
    int pivo = vetor[alto];
    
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
    
    return i + 1;
}

// Quick Sort V3 - Pivô no final
void quickSortV3(int* vetor, int tamanho) {
    if (tamanho <= 1) return;
    
    int pilha[100];
    int topo = -1;
    
    pilha[++topo] = 0;
    pilha[++topo] = tamanho - 1;
    
    while (topo >= 0) {
        int alto = pilha[topo--];
        int baixo = pilha[topo--];
        
        if (baixo < alto) {
            // Chama função de particionamento
            int pi = particionarV3(vetor, baixo, alto);
            
            // Empilha partições
            if (pi - baixo < alto - pi) {
                if (pi + 1 < alto) {
                    pilha[++topo] = pi + 1;
                    pilha[++topo] = alto;
                }
                if (baixo < pi - 1) {
                    pilha[++topo] = baixo;
                    pilha[++topo] = pi - 1;
                }
            } else {
                if (baixo < pi - 1) {
                    pilha[++topo] = baixo;
                    pilha[++topo] = pi - 1;
                }
                if (pi + 1 < alto) {
                    pilha[++topo] = pi + 1;
                    pilha[++topo] = alto;
                }
            }
        }
    }
}

// Função auxiliar para trocar dois elementos
void trocar(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Função para fazer heapify (Min Heap)
void heapifyMin(int* vetor, int tamanho, int i) {
    int menor = i;
    int esquerda = 2 * i + 1;
    int direita = 2 * i + 2;
    
    // Se o filho esquerdo é menor que a raiz
    if (esquerda < tamanho && vetor[esquerda] < vetor[menor]) {
        menor = esquerda;
    }
    
    // Se o filho direito é menor que o menor até agora
    if (direita < tamanho && vetor[direita] < vetor[menor]) {
        menor = direita;
    }
    
    // Se o menor não é a raiz
    if (menor != i) {
        trocar(&vetor[i], &vetor[menor]);
        
        // Recursivamente faz heapify na subárvore afetada
        heapifyMin(vetor, tamanho, menor);
    }
}

// Heap Sort Min - Ordenação por heap mínimo
void heapSortMin(int* vetor, int tamanho) {
    // Constrói o Min Heap (reorganiza o array)
    for (int i = tamanho / 2 - 1; i >= 0; i--) {
        heapifyMin(vetor, tamanho, i);
    }
    
    // Extrai elementos do heap um por um
    for (int i = tamanho - 1; i > 0; i--) {
        // Move a raiz atual (menor elemento) para o final
        trocar(&vetor[0], &vetor[i]);
        
        // Chama heapify na heap reduzida
        heapifyMin(vetor, i, 0);
    }
    
    // Como construímos um Min Heap, os elementos menores vão para o final
    // Precisamos inverter o array para obter ordem crescente
    for (int i = 0; i < tamanho / 2; i++) {
        trocar(&vetor[i], &vetor[tamanho - 1 - i]);
    }
}
