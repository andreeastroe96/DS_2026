#include <stdio.h>
#include <stdlib.h>



typedef struct {
    int   isbn;
    float price;
} Book;

typedef struct TreeNode {
    Book          info;
    struct TreeNode* left;
    struct TreeNode* right;
    int           balanceFactor;
} TreeNode;



Book read_book() {
    Book b;
    printf("  ISBN  : ");
    scanf("%d", &b.isbn);
    printf("  Price : ");
    scanf("%f", &b.price);
    return b;
}

void print_book(Book b) {
    printf("[ISBN: %d | Price: %.2f]", b.isbn, b.price);
}


TreeNode* create_node(Book b) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    if (!node) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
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
    int left_h = tree_height(root->left);
    int right_h = tree_height(root->right);
    return 1 + (left_h > right_h ? left_h : right_h);
}

int balance_factor(TreeNode* root) {
    if (root == NULL) return 0;
    return tree_height(root->left) - tree_height(root->right);
}

void update_bf(TreeNode* node) {
    if (node) node->balanceFactor = balance_factor(node);
}



TreeNode* rotate_left(TreeNode* root) {
    TreeNode* new_root = root->right;
    root->right = new_root->left;
    new_root->left = root;
    update_bf(root);
    update_bf(new_root);
    return new_root;
}

TreeNode* rotate_right(TreeNode* root) {
    TreeNode* new_root = root->left;
    root->left = new_root->right;
    new_root->right = root;
    update_bf(root);
    update_bf(new_root);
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
    update_bf(root);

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
    }

    return root;   
}



TreeNode* insert_node(Book b, TreeNode* root) {
    if (root == NULL)
        return create_node(b);

    if (b.isbn < root->info.isbn)
        root->left = insert_node(b, root->left);
    else if (b.isbn > root->info.isbn)
        root->right = insert_node(b, root->right);
    else {
        printf("  [!] ISBN %d already exists. Skipping.\n", b.isbn);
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
        TreeNode* tmp = root->right;
        free(root);
        return tmp;
    }

    if (root->right == NULL) {
        TreeNode* tmp = root->left;
        free(root);
        return tmp;
    }

    TreeNode* successor = find_min(root->right);
    root->info = successor->info;          
    root->right = delete_root_node(successor); 
    return balance(root);
}

TreeNode* delete_node(int isbn, TreeNode* root) {
    if (root == NULL) {
        printf("  [!] ISBN %d not found in tree.\n", isbn);
        return NULL;
    }

    if (isbn < root->info.isbn)
        root->left = delete_node(isbn, root->left);
    else if (isbn > root->info.isbn)
        root->right = delete_node(isbn, root->right);
    else
        return delete_root_node(root);  /* found it */

    return balance(root);
}



int main() {
    TreeNode* root = NULL;
    int n, isbn_to_delete;

    printf("=== AVL Tree - Books by ISBN ===\n\n");

    printf("How many books do you want to insert? ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nBook %d:\n", i + 1);
        Book b = read_book();
        root = insert_node(b, root);
    }

    printf("\n--- Tree (preorder) after insertions ---\n");
    if (root == NULL)
        printf("  (empty)\n");
    else
        print(root);

    printf("\nEnter ISBN to delete: ");
    scanf("%d", &isbn_to_delete);
    root = delete_node(isbn_to_delete, root);

    printf("\n--- Tree (preorder) after deletion ---\n");
    if (root == NULL)
        printf("  (empty)\n");
    else
        print(root);

   

    printf("\nDone.\n");
    return 0;
}