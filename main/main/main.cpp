#include <iostream>
#include <algorithm>

using namespace std;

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
    cin >> b.isbn >> b.price;
    return b;
}

void print_book(Book b) {
    cout << "ISBN: " << b.isbn << " | Price: " << b.price << endl;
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
    if (root != nullptr) {
        print_book(root->info);
        print(root->left);
        print(root->right);
    }
}

int tree_height(TreeNode* root) {
    if (root == nullptr) return 0;
    return 1 + max(tree_height(root->left), tree_height(root->right));
}

int balance_factor(TreeNode* root) {
    if (root == nullptr) return 0;
    return tree_height(root->left) - tree_height(root->right);
}

void update_bf(TreeNode* root) {
    if (root != nullptr) {
        root->balanceFactor = balance_factor(root);
    }
}

TreeNode* rotate_right(TreeNode* y) {
    TreeNode* x = y->left;
    TreeNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    update_bf(y);
    update_bf(x);
    return x;
}

TreeNode* rotate_left(TreeNode* x) {
    TreeNode* y = x->right;
    TreeNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    update_bf(x);
    update_bf(y);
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
    update_bf(root);
    if (root->balanceFactor > 1) {
        if (balance_factor(root->left) >= 0)
            return rotate_right(root);
        else
            return rotate_left_right(root);
    }
    if (root->balanceFactor < -1) {
        if (balance_factor(root->right) <= 0)
            return rotate_left(root);
        else
            return rotate_right_left(root);
    }
    return root;
}

TreeNode* insert_node(Book b, TreeNode* root) {
    if (root == nullptr) return create_node(b);
    if (b.isbn < root->info.isbn)
        root->left = insert_node(b, root->left);
    else if (b.isbn > root->info.isbn)
        root->right = insert_node(b, root->right);
    else
        return root;

    return balance(root);
}

TreeNode* get_min_value_node(TreeNode* node) {
    TreeNode* current = node;
    while (current->left != nullptr)
        current = current->left;
    return current;
}

TreeNode* delete_node(TreeNode* root, int isbn) {
    if (root == nullptr) return root;

    if (isbn < root->info.isbn)
        root->left = delete_node(root->left, isbn);
    else if (isbn > root->info.isbn)
        root->right = delete_node(root->right, isbn);
    else {
        if ((root->left == nullptr) || (root->right == nullptr)) {
            TreeNode* temp = root->left ? root->left : root->right;
            if (temp == nullptr) {
                temp = root;
                root = nullptr;
            }
            else
                *root = *temp;
            delete temp;
        }
        else {
            TreeNode* temp = get_min_value_node(root->right);
            root->info = temp->info;
            root->right = delete_node(root->right, temp->info.isbn);
        }
    }

    if (root == nullptr) return root;
    return balance(root);
}

int main() {
    TreeNode* root = nullptr;
    int n, delIsbn;

    cout << "Enter number of books: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter ISBN and Price: ";
        root = insert_node(read_book(), root);
    }

    cout << "\nPreorder Traversal:\n";
    print(root);

    cout << "\nEnter ISBN to delete: ";
    cin >> delIsbn;
    root = delete_node(root, delIsbn);

    cout << "\nPreorder Traversal after deletion:\n";
    print(root);

    return 0;
}