#include <stdio.h>
#include <windows.h>
#include <locale.h>
#include "BST.h"

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, ".UTF-8");
    TreeNode* root = NULL;
    int opcja = -1;
    int liczba = -1;
    int index = -1;
    while(opcja != 0)
    {
    system("cls");
    printf("\nAktualny stan drzewa: ");
    show(root);

    printf("\n\nCo chcesz zrobić?\n");
    printf("0. Zakończ program.\n");
    printf("1. Dodaj element.\n");
    printf("2. Usuń element.\n");
    printf("3. Wyświetl drzewo.\n");
    scanf("%i", &opcja);
    switch (opcja)
    {
    case 0:
        free_tree(root);
    	return 0;
    	break;

    case 1:
        printf("Wpisz liczbę jaką chcesz dodać: ");
        scanf("%i", &liczba);
        root = insert(root, liczba);
        break;
     case 2:
        printf("Wpisz liczbę jaką chcesz usunąć: ");
        scanf("%i", &liczba);
        root = delete(root, liczba);
        break;
    case 3:
        show_tree(root, 2);
        break;
    default:
        printf("Podaj właściwą opcję.");
        Sleep(1000);
        break;
    }
    }
    return 0;
}
