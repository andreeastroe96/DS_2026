#include <iostream>
#include <algorithm>

struct Book {
    int isbn;
    float price;
};

struct TreeNode {
    Book info;
    TreeNode* left;
    TreeNode* right;
    int balanceFactor;
};

Book read_book() {
    Book b;
    std::cin >> b.isbn >> b.price;
    return b;
}

void print_book(Book b) {
    std::cout << "ISBN: " << b.isbn << " | Price: " << b.price << std::endl;
}

TreeNode* create_node(Book b) {
    TreeNode* newNode = new TreeNode;
    newNode->info = b;
    newNode->left = nullptr;
    newNode->right = nullptr;
    newNode->balanceFactor = 0;
    return newNode;
}

void print(TreeNode* root) {
    if (root) {
        print_book(root->info);
        print(root->left);
        print(root->right);
    }
}

int tree_height(TreeNode* root) {
    if (!root) return 0;
    return 1 + std::max(tree_height(root->left), tree_height(root->right));
}

int balance_factor(TreeNode* root) {
    if (!root) return 0;
    return tree_height(root->right) - tree_height(root->left);
}
TreeNode* rotate_right(TreeNode* y) {
    TreeNode* x = y->left;
    TreeNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    return x;
}

TreeNode* rotate_left(TreeNode* x) {
    TreeNode* y = x->right;
    TreeNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    return y;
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
    root->balanceFactor = balance_factor(root);

    if (root->balanceFactor == -2) {
        if (balance_factor(root->left) <= 0)
            root = rotate_right(root);
        else
            root = rotate_left_right(root);
    }
    else if (root->balanceFactor == 2) {
        if (balance_factor(root->right) >= 0)
            root = rotate_left(root);
        else
            root = rotate_right_left(root);
    }
    return root;
}

TreeNode* insert_node(Book b, TreeNode* root) {
    if (!root) return create_node(b);

    if (b.isbn < root->info.isbn)
        root->left = insert_node(b, root->left);
    else if (b.isbn > root->info.isbn)
        root->right = insert_node(b, root->right);
    else
        return root;

    return balance(root);
}

TreeNode* delete_node(TreeNode* root, int isbn) {
    if (!root) return root;

    if (isbn < root->info.isbn)
        root->left = delete_node(root->left, isbn);
    else if (isbn > root->info.isbn)
        root->right = delete_node(root->right, isbn);
    else {
        if (!root->left || !root->right) {
            TreeNode* temp = root->left ? root->left : root->right;
            if (!temp) {
                temp = root;
                root = nullptr;
            }
            else
                *root = *temp;
            delete temp;
        }
        else {
            TreeNode* temp = root->right;
            while (temp->left) temp = temp->left;
            root->info = temp->info;
            root->right = delete_node(root->right, temp->info.isbn);
        }
    }

    if (!root) return root;
    return balance(root);
}

int main() {
    TreeNode* root = nullptr;
    int n, searchIsbn;

    std::cin >> n;

    for (int i = 0; i < n; i++) {
        root = insert_node(read_book(), root);
    }

    print(root);

    std::cin >> searchIsbn;
    root = delete_node(root, searchIsbn);

    print(root);

    return 0;
}