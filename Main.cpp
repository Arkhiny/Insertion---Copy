// Main.cpp - Função principal e fluxo do programa
#include <stdio.h>

// Declaração de funções externas
extern int lerOpcao();
extern void exibirMenuPrincipal();
extern void processarSelecaoTipo(int algoritmo);

int main() {
    int opcao;
    
    printf("===============================================\n");
    printf("    BEM-VINDO AOS ALGORITMOS DE ORDENACAO\n");
    printf("===============================================\n");
    
    do {
        exibirMenuPrincipal();
        opcao = lerOpcao();
        
        switch(opcao) {
            case 1: // Insertion Sort
                processarSelecaoTipo(1);
                break;
                
            case 2: // Selection Sort
                processarSelecaoTipo(2);
                break;
                
            case 3: // Shell Sort
                processarSelecaoTipo(3);
                break;
                
            case 4: // Bubble Sort
                processarSelecaoTipo(4);
                break;
                
            case 5: // Merge Sort
                processarSelecaoTipo(5);
                break;
                
            case 6: // Quick Sort
                processarSelecaoTipo(6);
                break;
                
            case 7: // Sair
                printf("\nSaindo do programa...\n");
                break;
                
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
        
    } while(opcao != 7);
    
    return 0;
}