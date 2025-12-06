//Drzewo BST w wersji bez dublowania wartości. Nie dodaje elementu do drzewa, jeśli ta wartość już jest w drzewie
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <locale.h>

// Struktura węzła drzewa BST
typedef struct TreeNode {
    int data;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

// Tworzenie nowego węzła
TreeNode* create_node(int value) {
    TreeNode* new_node = (TreeNode*)malloc(sizeof(TreeNode));
    if (new_node == NULL) {
        printf("Błąd alokacji pamięci!\n");
        return NULL;
    }
    new_node->data = value;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// Wstawianie elementu do drzewa BST
TreeNode* insert(TreeNode* root, int value) {
    // Jeśli drzewo jest puste, utwórz nowy węzeł
    if (root == NULL) {
        return create_node(value);
    }
    // W przeciwnym razie, rekurencyjnie znajdź odpowiednie miejsce
    if (value < root->data) {
        root->left = insert(root->left, value);
    } else if (value > root->data) {
        root->right = insert(root->right, value);
    }
    // Jeśli wartość już istnieje, nic nie rób (lub można zliczać wystąpienia)
    return root;
}

// Wyszukiwanie elementu w drzewie
TreeNode* search(TreeNode* root, int value) {
    // Jeśli korzeń jest NULL lub wartość jest w korzeniu
    if (root == NULL || root->data == value) {
        return root;
    }
    // Jeśli szukana wartość jest mniejsza niż korzeń
    if (value < root->data) {
        return search(root->left, value);
    }
    // Jeśli szukana wartość jest większa niż korzeń
    return search(root->right, value);
}

// Znajdowanie minimalnej wartości w drzewie
TreeNode* find_min(TreeNode* root) {
    if (root == NULL) {
        return NULL;
    }
    // Przechodź do lewego dziecka, aż dojdziesz do końca
    while (root->left != NULL) {
        root = root->left;
    }

    return root;
}

// Znajdowanie maksymalnej wartości w drzewie
TreeNode* find_max(TreeNode* root) {
    if (root == NULL) {
        return NULL;
    }

    // Przechodź do prawego dziecka, aż dojdziesz do końca
    while (root->right != NULL) {
        root = root->right;
    }

    return root;
}

// Usuwanie elementu z drzewa BST
TreeNode* delete(TreeNode* root, int value) {
    if (root == NULL) {
        return root;
    }
    // Znajdź węzeł do usunięcia
    if (value < root->data) {
        root->left = delete(root->left, value);
    } else if (value > root->data) {
        root->right = delete(root->right, value);
    } else {
        // Znaleziono węzeł do usunięcia

        // Przypadek 1: Węzeł z jednym dzieckiem lub bez dzieci
        if (root->left == NULL) {
            TreeNode* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            TreeNode* temp = root->left;
            free(root);
            return temp;
        }
        // Przypadek 2: Węzeł z dwoma dziećmi
        // Znajdź następnik (najmniejszy w prawym poddrzewie)
        TreeNode* temp = find_min(root->right);
        // Skopiuj dane następnika do bieżącego węzła
        root->data = temp->data;
        // Usuń następnik
        root->right = delete(root->right, temp->data);
    }
    return root;
}

// Przechodzenie Inorder (lewe, korzeń, prawe)
void inorder_traversal(TreeNode* root) {
    if (root != NULL) {
        inorder_traversal(root->left);
        printf("%d ", root->data);
        inorder_traversal(root->right);
    }
}

// Przechodzenie Preorder (korzeń, lewe, prawe)
void preorder_traversal(TreeNode* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder_traversal(root->left);
        preorder_traversal(root->right);
    }
}

// Przechodzenie Postorder (lewe, prawe, korzeń)
void postorder_traversal(TreeNode* root) {
    if (root != NULL) {
        postorder_traversal(root->left);
        postorder_traversal(root->right);
        printf("%d ", root->data);
    }
}

// Przechodzenie poziomami (BFS)
void level_order_traversal(TreeNode* root) {
    if (root == NULL) {
        return;
    }

    // Kolejka dla BFS
    TreeNode* queue[100];
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        TreeNode* current = queue[front++];
        printf("%d ", current->data);

        if (current->left != NULL) {
            queue[rear++] = current->left;
        }
        if (current->right != NULL) {
            queue[rear++] = current->right;
        }
    }
}

// Wysokość drzewa
int height(TreeNode* root) {
    if (root == NULL) {
        return -1;  // wysokość pustego drzewa to -1
    }

    int left_height = height(root->left);
    int right_height = height(root->right);

    return (left_height > right_height ? left_height : right_height) + 1;
}

// Liczba węzłów w drzewie
int count_nodes(TreeNode* root) {
    if (root == NULL) {
        return 0;
    }

    return 1 + count_nodes(root->left) + count_nodes(root->right);
}

// Sprawdzanie czy drzewo jest BST
int is_bst_util(TreeNode* root, int min, int max) {
    if (root == NULL) {
        return 1;
    }

    if (root->data < min || root->data > max) {
        return 0;
    }

    return is_bst_util(root->left, min, root->data - 1) &&
           is_bst_util(root->right, root->data + 1, max);
}

int is_bst(TreeNode* root) {
    return is_bst_util(root, INT_MIN, INT_MAX);
}

// 14. Zwalnianie pamięci drzewa
void free_tree(TreeNode* root) {
    if (root != NULL) {
        free_tree(root->left);
        free_tree(root->right);
        free(root);
    }
}

// Wyświetlenie drzewa
void show_tree(TreeNode* root, int space) {
    if (root == NULL) {
        return;
    }
    // Zwiększ odstęp między poziomami
    space += 10;
    // Najpierw prawe dziecko
    show_tree(root->right, space);
    // Wydrukuj bieżący węzeł po odstępie
    printf("\n");
    for (int i = 10; i < space; i++) {
        printf(" ");
    }
    printf("%d\n", root->data);
    // Potem lewe dziecko
    show_tree(root->left, space);
}

void show(TreeNode* root) {
    show_tree(root, 0);
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001); // Dla wejścia też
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
    printf("0. Zakończyć program.\n");
    printf("1. Dodać element.\n");
    printf("2. Usunąć element.\n");
    printf("3. Wyświetlić drzewo.\n");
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
