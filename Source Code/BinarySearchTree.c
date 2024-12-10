#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int insert(struct node** subtreePtr, char* data);
void print_tree_postorder(struct node* subtree);
char* find_max(struct node* subtree);

struct node {
    char* data;
    struct tree_node* leftPtr;
    struct tree_node* rightPtr;
};

int insert(struct node** subtreePtr, char* data) {
    if (*subtreePtr == NULL) {
        *subtreePtr = malloc(sizeof(struct node));
        (*subtreePtr)->data = data;
        (*subtreePtr)->leftPtr = NULL;
        (*subtreePtr)->rightPtr = NULL;
    }
    else {
        if (strcmp((*subtreePtr)->data, data) == 0) {
            return -1;
        }
        else {
            if (strcmp(data, (*subtreePtr)->data) < 0) {
                insert(&((*subtreePtr)->leftPtr), data);
            }
            else {
                insert(&((*subtreePtr)->rightPtr), data);
            }
        }
    }
    return 0;
}

void print_tree_postorder(struct node* subtree) {
    print_tree_postorder(subtree->leftPtr);
    print_tree_postorder(subtree->rightPtr);
    printf("%s", subtree->data);
}

char* find_max(struct node* subtree) {
    if (subtree == NULL) {
		puts("Null pointer error");
		exit(1);
	}
	if (subtree->rightPtr != NULL) 	{
		return find_min(subtree->rightPtr);
	}
	else
	{
		return subtree->data;
	}
}

int main(void) {
    struct node* treePtr = NULL;
    
    insert(&treePtr, "Hello");
    insert(&treePtr, "World");
    insert(&treePtr, "I");
    insert(&treePtr, "am");
    insert(&treePtr, "Chris");

    print_tree_postorder(treePtr);

    return 0;
}