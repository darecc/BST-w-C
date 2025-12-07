// Struktura wêz³a drzewa BST
typedef struct TreeNode {
    int data;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

TreeNode* create_node(int value);
TreeNode* insert(TreeNode* root, int value);
TreeNode* search(TreeNode* root, int value);
TreeNode* find_min(TreeNode* root);
TreeNode* find_max(TreeNode* root);
TreeNode* delete(TreeNode* root, int value);
void inorder_traversal(TreeNode* root);
void preorder_traversal(TreeNode* root);
void postorder_traversal(TreeNode* root);
void level_order_traversal(TreeNode* root);
int height(TreeNode* root);
int count_nodes(TreeNode* root);
int is_bst_util(TreeNode* root, int min, int max);
int is_bst(TreeNode* root);
void free_tree(TreeNode* root);
void show_tree(TreeNode* root, int space);
void show(TreeNode* root);
