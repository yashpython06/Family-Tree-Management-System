
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

// Binary Tree Node
struct Node {
    char name[MAX];
    struct Node *left;
    struct Node *right;
};

// Create a new family member
struct Node* createNode(char name[]) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    strcpy(newNode->name, name);
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// Search for a member
struct Node* searchMember(struct Node *root, char name[]) {
    if (root == NULL)
        return NULL;

    if (strcmp(root->name, name) == 0)
        return root;

    struct Node *found = searchMember(root->left, name);

    if (found != NULL)
        return found;

    return searchMember(root->right, name);
}

// Check whether a name already exists
int nameExists(struct Node *root, char name[]) {
    return searchMember(root, name) != NULL;
}

// Add a child to a parent
void insertMember(struct Node *root) {
    if (root == NULL) {
        printf("Family tree is empty. Add the root member first.\n");
        return;
    }

    char parentName[MAX], childName[MAX], side;

    printf("Enter parent name: ");
    fgets(parentName, MAX, stdin);
    parentName[strcspn(parentName, "\n")] = '\0';

    struct Node *parent = searchMember(root, parentName);

    if (parent == NULL) {
        printf("Parent not found!\n");
        return;
    }

    printf("Enter new member name: ");
    fgets(childName, MAX, stdin);
    childName[strcspn(childName, "\n")] = '\0';

    if (strlen(childName) == 0) {
        printf("Name cannot be empty!\n");
        return;
    }

    if (nameExists(root, childName)) {
        printf("This name already exists. Use unique names.\n");
        return;
    }

    printf("Add as Left or Right child? (L/R): ");
    scanf(" %c", &side);
    getchar();

    if (side == 'L' || side == 'l') {
        if (parent->left != NULL) {
            printf("Left child already exists!\n");
            return;
        }

        parent->left = createNode(childName);
    }
    else if (side == 'R' || side == 'r') {
        if (parent->right != NULL) {
            printf("Right child already exists!\n");
            return;
        }

        parent->right = createNode(childName);
    }
    else {
        printf("Invalid choice!\n");
        return;
    }

    printf("Family member added successfully!\n");
}

// Display family tree
void displayTree(struct Node *root, int level, char position) {
    if (root == NULL)
        return;

    for (int i = 0; i < level; i++)
        printf("    ");

    if (level == 0)
        printf("%s (Root)\n", root->name);
    else
        printf("|-- %s (%c)\n", root->name, position);

    displayTree(root->left, level + 1, 'L');
    displayTree(root->right, level + 1, 'R');
}

// Preorder Traversal: Root, Left, Right
void preorder(struct Node *root) {
    if (root == NULL)
        return;

    printf("%s  ", root->name);
    preorder(root->left);
    preorder(root->right);
}

// Inorder Traversal: Left, Root, Right
void inorder(struct Node *root) {
    if (root == NULL)
        return;

    inorder(root->left);
    printf("%s  ", root->name);
    inorder(root->right);
}

// Postorder Traversal: Left, Right, Root
void postorder(struct Node *root) {
    if (root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);
    printf("%s  ", root->name);
}

// Free an entire tree
void freeTree(struct Node *root) {
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

// Delete a member and their entire subtree
int deleteMember(struct Node **root, char name[]) {
    if (*root == NULL)
        return 0;

    if (strcmp((*root)->name, name) == 0) {
        freeTree(*root);
        *root = NULL;
        return 1;
    }

    if (deleteMember(&((*root)->left), name))
        return 1;

    return deleteMember(&((*root)->right), name);
}

// Read a menu choice safely
int readChoice(void) {
    char line[20];
    fgets(line, sizeof(line), stdin);
    return atoi(line);
}

int main() {
    struct Node *root = NULL;
    int choice;
    char name[MAX];

    do {
        printf("\n========== FAMILY TREE MANAGEMENT SYSTEM ==========\n");
        printf("1. Add Root Member\n");
        printf("2. Add Family Member\n");
        printf("3. Search Member\n");
        printf("4. Display Family Tree\n");
        printf("5. Preorder Traversal\n");
        printf("6. Inorder Traversal\n");
        printf("7. Postorder Traversal\n");
        printf("8. Delete Member (and descendants)\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");

        choice = readChoice();

        switch (choice) {
            case 1:
                if (root != NULL) {
                    printf("Root member already exists!\n");
                } else {
                    printf("Enter root member name: ");
                    fgets(name, MAX, stdin);
                    name[strcspn(name, "\n")] = '\0';

                    if (strlen(name) == 0) {
                        printf("Name cannot be empty!\n");
                    } else {
                        root = createNode(name);
                        printf("Root member added successfully!\n");
                    }
                }
                break;

            case 2:
                insertMember(root);
                break;

            case 3:
                printf("Enter member name to search: ");
                fgets(name, MAX, stdin);
                name[strcspn(name, "\n")] = '\0';

                if (searchMember(root, name) != NULL)
                    printf("%s found in the family tree!\n", name);
                else
                    printf("%s not found!\n", name);
                break;

            case 4:
                if (root == NULL)
                    printf("Family tree is empty!\n");
                else {
                    printf("\nFamily Tree:\n");
                    displayTree(root, 0, ' ');
                }
                break;

            case 5:
                printf("Preorder: ");
                preorder(root);
                printf("\n");
                break;

            case 6:
                printf("Inorder: ");
                inorder(root);
                printf("\n");
                break;

            case 7:
                printf("Postorder: ");
                postorder(root);
                printf("\n");
                break;

            case 8:
                printf("Enter member name to delete: ");
                fgets(name, MAX, stdin);
                name[strcspn(name, "\n")] = '\0';

                if (deleteMember(&root, name))
                    printf("Member and their descendants deleted successfully!\n");
                else
                    printf("Member not found!\n");
                break;

            case 9:
                freeTree(root);
                root = NULL;
                printf("Exiting Family Tree Management System. Goodbye!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 9);

    return 0;
}
