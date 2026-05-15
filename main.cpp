#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>

typedef struct
{
	int isbn;
	float price;
} Book;

typedef struct TreeNode {
	Book info;
	struct TreeNode* left;
	struct TreeNode* right;
	int balanceFactor;
} TreeNode;

Book read_book()
{
	Book b;
	printf("Enter ISBN: ");
	scanf("%d", &b.isbn);
	printf("Enter price: ");
	scanf("%f", &b.price);
	return b;
}

TreeNode* delete_node(int isbn, TreeNode* root);

void print_book(Book b)
{
	printf("ISBN: %d | Price: %.2f\n", b.isbn, b.price);
}

int maxx(int a, int b)
{
	return (a > b) ? a : b;
}

int tree_height(TreeNode* root)
{
	if (root == NULL)
	{
		return 0;
	}
	return 1 + maxx(tree_height(root->left), tree_height(root->right));
}

int balance_factor(TreeNode* root)
{
	if (root == NULL)
	{
		return 0;
	}
	return tree_height(root->left) - tree_height(root->right);
}

TreeNode* create_node(Book b)
{
	TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
	node->info = b;
	node->left = NULL;
	node->right = NULL;
	node->balanceFactor = 0;
	return node;
}

void print(TreeNode* root)
{
	if (root != NULL)
	{
		print_book(root->info);
		print(root->left);
		print(root->right);
	}
}

TreeNode* rotate_right(TreeNode* root)
{
	TreeNode* newRoot = root->left;
	TreeNode* temp = newRoot->right;
	newRoot->right = root;
	root->left = temp;
	root->balanceFactor = balance_factor(root);
	newRoot->balanceFactor = balance_factor(newRoot);
	return newRoot;
}

TreeNode* rotate_left(TreeNode* root)
{
	TreeNode* newRoot = root->right;
	TreeNode* temp = newRoot->left;
	newRoot->left = root;
	root->right = temp;
	root->balanceFactor = balance_factor(root);
	newRoot->balanceFactor = balance_factor(newRoot);
	return newRoot;
}

TreeNode* rotate_left_right(TreeNode* root)
{
	root->left = rotate_left(root->left);
	return rotate_right(root);
}

TreeNode* rotate_right_left(TreeNode* root)
{
	root->right = rotate_right(root->right);
	return rotate_left(root);
}

TreeNode* balance(TreeNode* root)
{
	if (root == NULL)
	{
		return root;
	}
	root->balanceFactor = balance_factor(root);
	if (root->balanceFactor == 2)
	{
		if (balance_factor(root->left) >= 0)
		{
			return rotate_right(root);
		}
		else
		{
			return rotate_left_right(root);
		}
	}
	if (root->balanceFactor == -2)
	{
		if (balance_factor(root->right) <= 0)
		{
			return rotate_left(root);
		}
		else
		{
			return rotate_right_left(root);
		}
	}
	return root;
}

TreeNode* insert_node(Book b, TreeNode* root)
{
	if (root == NULL)
	{
		return create_node(b);
	}
	if (b.isbn < root->info.isbn)
	{
		root->left = insert_node(b, root->left);
	}
	else if(b.isbn > root->info.isbn)
	{
		root->right = insert_node(b, root->right);
	}
	else
	{
		printf("Duplicate ISBN not allowed!\n");
		return root;
	}
	return balance(root);
}

TreeNode* find_min(TreeNode* root)
{
	while (root && root->left != NULL)
	{
		root = root->left;
	}
	return root;
}

TreeNode* delete_root_node(TreeNode* root)
{
	if (root->left == NULL && root->right == NULL)
	{
		free(root);
		return NULL;
	}
	if (root->left == NULL)
	{
		TreeNode* temp = root->right;
		free(root);
		return temp;
	}
	if (root->right == NULL)
	{
		TreeNode* temp = root->left;
		free(root);
		return temp;
	}
	TreeNode* successor = find_min(root->right);
	root->info = successor->info;
	root->right = delete_node(successor->info.isbn, root->right);
	return balance(root);
}

TreeNode* delete_node(int isbn, TreeNode* root) {

	if (root == NULL)
	{
		return NULL;
	}
	if (isbn < root->info.isbn)
	{
		root->left = delete_node(isbn, root->left);
	}
	else if (isbn > root->info.isbn)
	{
		root->right = delete_node(isbn, root->right);
	}
	else
	{
		return delete_root_node(root);
	}

	return balance(root);
}


void free_tree(TreeNode* root)
{
	if (root != NULL)
	{
		free_tree(root->left);
		free_tree(root->right);
		free(root);
	}
}

int main()
{
	TreeNode* root = NULL;
	int n;
	printf("How many books? ");
	scanf("%d", &n);
	for (int i = 0; i < n; i++)
	{
		printf("\nBook %d\n", i + 1);
		Book b = read_book();
		root = insert_node(b, root);
	}
	printf("\n=== PREORDER TREE ===\n");
	print(root);
	int isbnToDelete;
	printf("\nEnter ISBN to delete: ");
	scanf("%d", &isbnToDelete);
	root = delete_node(isbnToDelete, root);
	printf("\n=== TREE AFTER DELETION ===\n");
	print(root);
	free_tree(root);
	return 0;
}