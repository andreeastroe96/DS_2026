#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>

typedef struct Book {
    int isbn;
    float price;
} Book;

typedef struct TreeNode {
    Book info;
    struct TreeNode* left;
    struct TreeNode* right;
    int balanceFactor;
} TreeNode;


Book read_book();
void print_book(Book b);
TreeNode* create_node(Book b);
void print(TreeNode* root);
int max_int(int a, int b);
int tree_height(TreeNode* root);
int balance_factor(TreeNode* root);
void update_balance_factor(TreeNode* root);
TreeNode* rotate_right(TreeNode* root);
TreeNode* rotate_left(TreeNode* root);
TreeNode* rotate_left_right(TreeNode* root);
TreeNode* rotate_right_left(TreeNode* root);
TreeNode* balance(TreeNode* root);
TreeNode* insert_node(Book b, TreeNode* root);
TreeNode* find_min(TreeNode* root);
TreeNode* delete_root_node(TreeNode* root);
TreeNode* delete_node(TreeNode* root, int isbn);
void free_tree(TreeNode* root);


Book read_book() {
    Book b;

    printf("ISBN: ");
    scanf("%d", &b.isbn);

    printf("Price: ");
    scanf("%f", &b.price);

    return b;
}

void print_book(Book b) {
    printf("ISBN: %d | Price: %.2f | BF: ", b.isbn, b.price);
}


TreeNode* create_node(Book b) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));

    if (node == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    node->info = b;
    node->left = NULL;
    node->right = NULL;
    node->balanceFactor = 0;

    return node;
}


void print(TreeNode* root) {
    if (root != NULL) {
        print_book(root->info);
        printf("%d\n", root->balanceFactor);

        print(root->left);
        print(root->right);
    }
}


int max_int(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

int tree_height(TreeNode* root) {
    if (root == NULL) {
        return 0;
    }

    int leftHeight = tree_height(root->left);
    int rightHeight = tree_height(root->right);

    return 1 + max_int(leftHeight, rightHeight);
}

int balance_factor(TreeNode* root) {
    if (root == NULL) {
        return 0;
    }

    return tree_height(root->left) - tree_height(root->right);
}

void update_balance_factor(TreeNode* root) {
    if (root != NULL) {
        root->balanceFactor = balance_factor(root);
    }
}


TreeNode* rotate_right(TreeNode* root) {
    TreeNode* newRoot = root->left;
    TreeNode* temp = newRoot->right;

    newRoot->right = root;
    root->left = temp;

    update_balance_factor(root);
    update_balance_factor(newRoot);

    return newRoot;
}

TreeNode* rotate_left(TreeNode* root) {
    TreeNode* newRoot = root->right;
    TreeNode* temp = newRoot->left;

    newRoot->left = root;
    root->right = temp;

    update_balance_factor(root);
    update_balance_factor(newRoot);

    return newRoot;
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
    if (root == NULL) {
        return NULL;
    }

    update_balance_factor(root);

    if (root->balanceFactor == 2) {
        if (balance_factor(root->left) >= 0) {
            root = rotate_right(root);
        }
        else {
            root = rotate_left_right(root);
        }
    }
    else if (root->balanceFactor == -2) {
        if (balance_factor(root->right) <= 0) {
            root = rotate_left(root);
        }
        else {
            root = rotate_right_left(root);
        }
    }

    update_balance_factor(root);

    return root;
}


TreeNode* insert_node(Book b, TreeNode* root) {
    if (root == NULL) {
        return create_node(b);
    }

    if (b.isbn < root->info.isbn) {
        root->left = insert_node(b, root->left);
    }
    else if (b.isbn > root->info.isbn) {
        root->right = insert_node(b, root->right);
    }
    else {
        printf("Book with ISBN %d already exists!\n", b.isbn);
        return root;
    }

    return balance(root);
}


TreeNode* find_min(TreeNode* root) {
    while (root != NULL && root->left != NULL) {
        root = root->left;
    }

    return root;
}

TreeNode* delete_root_node(TreeNode* root) {
    if (root == NULL) {
        return NULL;
    }

    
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
        TreeNode* temp = root->left;
        free(root);
        return temp;
    }

    TreeNode* successor = find_min(root->right);
    root->info = successor->info;
    root->right = delete_node(root->right, successor->info.isbn);

    return balance(root);
}

TreeNode* delete_node(TreeNode* root, int isbn) {
    if (root == NULL) {
        printf("Book with ISBN %d was not found.\n", isbn);
        return NULL;
    }

    if (isbn < root->info.isbn) {
        root->left = delete_node(root->left, isbn);
    }
    else if (isbn > root->info.isbn) {
        root->right = delete_node(root->right, isbn);
    }
    else {
        root = delete_root_node(root);
    }

    return balance(root);
}

void free_tree(TreeNode* root) {
    if (root != NULL) {
        free_tree(root->left);
        free_tree(root->right);
        free(root);
    }
}


int main() {
    TreeNode* root = NULL;
    int n;
    int isbnToDelete;

    printf("Number of books: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nBook %d:\n", i + 1);
        Book b = read_book();
        root = insert_node(b, root);
    }

    printf("\nAVL Tree preorder before deletion:\n");
    print(root);

    printf("\nISBN to delete: ");
    scanf("%d", &isbnToDelete);

    root = delete_node(root, isbnToDelete);

    printf("\nAVL Tree preorder after deletion:\n");
    print(root);

    free_tree(root);

    return 0;
}