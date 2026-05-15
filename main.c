#include <stdio.h>
#include <stdlib.h>


typedef struct {
    int isbn;
    float price;
} Book;

typedef struct TreeNode {
    Book info;
    struct TreeNode* left;
    struct TreeNode* right;
    int balanceFactor;
} TreeNode;


Book read_book() {
    Book b;
    printf("  isbn: ");
    scanf("%d", &b.isbn);
    printf("  pret: ");
    scanf("%f", &b.price);
    return b;
}

void print_book(Book b) {
    printf(" isbn %d | pret: %.2f", b.isbn, b.price);
}


TreeNode* create_node(Book b) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    if (!node) {
        printf("n a mers alocarea de memmorie \n");
        exit(1);
    }
    node->info = b;
    node->left = NULL;
    node->right = NULL;
    node->balanceFactor = 0;
    return node;
}


void print(TreeNode* root) {
    if (root == NULL) return;
    print_book(root->info);
    printf(" (bf=%d)\n", root->balanceFactor);
    print(root->left);
    print(root->right);
}


int tree_height(TreeNode* root) {
    if (root == NULL) return -1;
    int left_h  = tree_height(root->left);
    int right_h = tree_height(root->right);
    return 1 + (left_h > right_h ? left_h : right_h);
}

int balance_factor(TreeNode* root) {
    if (root == NULL) return 0;
    return tree_height(root->left) - tree_height(root->right);
}


TreeNode* rotate_left(TreeNode* root) {
    TreeNode* new_root = root->right;
    root->right        = new_root->left;
    new_root->left     = root;

    root->balanceFactor     = balance_factor(root);
    new_root->balanceFactor = balance_factor(new_root);

    return new_root;
}

TreeNode* rotate_right(TreeNode* root) {
    TreeNode* new_root = root->left;
    root->left         = new_root->right;
    new_root->right    = root;

    root->balanceFactor     = balance_factor(root);
    new_root->balanceFactor = balance_factor(new_root);

    return new_root;
}

TreeNode* rotate_left_right(TreeNode* root) {
    root->left = rotate_left(root->left);
    return rotate_right(root);
}

TreeNode* rotate_right_left(TreeNode* root) {
    root->right = rotate_right(root->right);
    return rotate_left(root);
}


TreeNode* balance(TreeNode* root) {
    if (root == NULL) return NULL;

    root->balanceFactor = balance_factor(root);

    if (root->balanceFactor == 2) {
        
        if (balance_factor(root->left) >= 0)
            return rotate_right(root);          
        else
            return rotate_left_right(root);    
    }

    if (root->balanceFactor == -2) {
        if (balance_factor(root->right) <= 0)
            return rotate_left(root);          
        else
            return rotate_right_left(root);     

    return root;
}


TreeNode* insert_node(Book b, TreeNode* root) {
    if (root == NULL)
        return create_node(b);

    if (b.isbn < root->info.isbn)
        root->left  = insert_node(b, root->left);
    else if (b.isbn > root->info.isbn)
        root->right = insert_node(b, root->right);
    else {
        printf("  cartea cu isbn %d exista deja \n", b.isbn);
        return root;
    }

    return balance(root);
}


TreeNode* find_min(TreeNode* root) {
    while (root->left != NULL)
        root = root->left;
    return root;
}

TreeNode* delete_root_node(TreeNode* root) {
    if (root->left == NULL && root->right == NULL) {
        free(root);
        return NULL;
    }

    if (root->left == NULL) {
        TreeNode* temp = root->right;
        free(root);
        return temp;
    }

    if (root->right == NULL) {
        TreeNode* temp = root->left;//numai din stanga
        free(root);
        return temp;
    }

    TreeNode* successor = find_min(root->right);
    root->info  = successor->info;
    root->right = delete_root_node(successor);  
    return balance(root);
}

TreeNode* delete_node(int isbn, TreeNode* root) {
    if (root == NULL) {
        printf("  cartea cu isbn %d nu a fost gasita \n", isbn);
        return NULL;
    }

    if (isbn < root->info.isbn)
        root->left  = delete_node(isbn, root->left);
    else if (isbn > root->info.isbn)
        root->right = delete_node(isbn, root->right);
    else
        root = delete_root_node(root);

    return balance(root);
}


int main() {
    TreeNode* root = NULL;
    int n, isbn;

    printf(" avl tree pt gestiune carti \n\n");

    printf(" introduceti numarul de carti: ");
    scanf("%d", &n);

    printf("\n introducem cartile  \n");
    for (int i = 0; i < n; i++) {
        printf("Carte %d:\n", i + 1);
        Book b = read_book();
        root = insert_node(b, root);
    }

    printf("\n arborele avl facut preordine \n");
    print(root);

    printf("\n punem isbn-ul cartii de sters: ");
    scanf("%d", &isbn);
    root = delete_node(isbn, root);

    printf("\n arborele avl dupa stergere\n");
    print(root);

    printf("\n done.\n");
    return 0;
}
