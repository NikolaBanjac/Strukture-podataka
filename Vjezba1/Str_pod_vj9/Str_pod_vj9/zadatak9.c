#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BROJ_ELEMENATA 10
#define DONJA 10
#define GORNJA 90

struct tree;
typedef struct tree* treePos;
struct tree {
	int value;
	treePos left;
	treePos right;
};

treePos insert(treePos root, int value);
int replace(treePos root);
void printInorder(treePos root);
void inorderToFile(treePos root, FILE* fp);
treePos deleteTree(treePos root);

int main(void)
{
	treePos root = NULL;
	FILE* fp = NULL;
	int i = 0, value = 0;

	srand((unsigned)time(NULL));  /*funkcija za slucajne brojeve ovisne o vremenu*/

	fp = fopen("inorder.txt", "w");
	if (fp == NULL) {
		printf("Greska pri otvaranju datoteke!\n");
		return -1;
	}

	/* a) stvaranje stabla od slucajnih brojeva iz <10, 90> */
	printf("Generirani brojevi: ");
	for (i = 0; i < BROJ_ELEMENATA; i++) {
		value = rand() % (GORNJA - DONJA - 1) + DONJA + 1;		/*slucajni brojevi u tocnom intervalu*/
		printf("%d ", value);
		root = insert(root, value);
	}

	printf("\nInorder nakon insert: ");
	printInorder(root);
	fprintf(fp, "Inorder nakon insert: ");
	inorderToFile(root, fp);

	/* b) zamjena vrijednosti sumom potomaka */
	replace(root);

	printf("\nInorder nakon replace: ");
	printInorder(root);
	printf("\n");
	fprintf(fp, "\nInorder nakon replace: ");
	inorderToFile(root, fp);
	fprintf(fp, "\n");

	fclose(fp);
	root = deleteTree(root);

	return 0;
}

/* veci ili jednak broj ide lijevo, manji desno */
treePos insert(treePos root, int value)
{
	if (root == NULL) {
		root = (treePos)malloc(sizeof(struct tree));
		if (root == NULL) {
			printf("Greska pri alokaciji memorije!\n");
			return NULL;
		}
		root->value = value;
		root->left = NULL;
		root->right = NULL;
	}
	else if (value >= root->value)
		root->left = insert(root->left, value);
	else
		root->right = insert(root->right, value);

	return root;
}

/* vraca sumu podstabla s korijenom root prije zamjene */
int replace(treePos root)
{
	int prevValue = 0;

	if (root == NULL)
		return 0;

	prevValue = root->value;
	root->value = replace(root->left) + replace(root->right);

	return root->value + prevValue;		/*vraca pokazivac*/
}

void printInorder(treePos root)
{
	if (root == NULL)
		return;

	printInorder(root->left);
	printf("%d ", root->value);
	printInorder(root->right);
}

void inorderToFile(treePos root, FILE* fp)
{
	if (root == NULL)
		return;

	inorderToFile(root->left, fp);
	fprintf(fp, "%d ", root->value);
	inorderToFile(root->right, fp);
}

treePos deleteTree(treePos root)
{
	if (root != NULL) {
		root->left = deleteTree(root->left);
		root->right = deleteTree(root->right);
		free(root);
	}
	return NULL;
}