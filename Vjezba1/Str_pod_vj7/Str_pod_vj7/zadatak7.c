#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Directory* dirPosition;
struct Directory {
	char name[50];
	dirPosition subdir;
	dirPosition next;
};
typedef struct Stack* stackPosition;
struct Stack {
	dirPosition dir;
	stackPosition next;
};

dirPosition createDir(char* name);
int md(dirPosition current, char* name);
dirPosition findDir(dirPosition current, char* name);
int push(stackPosition head, dirPosition dir);
int pop(stackPosition head);
dirPosition top(stackPosition head);
int printDir(dirPosition current, int level);
int freeTree(dirPosition current);
int freeStack(stackPosition head);

int main()
{
	struct Stack head = { .dir = NULL, .next = NULL };
	dirPosition root = createDir("C:");
	dirPosition current = NULL, found = NULL;
	char name[50];
	int choice = 0;

	if (root == NULL)
		return -1;
	push(&head, root);		//root stavlja na stog//

	do {
		current = top(&head);
		printf("\n%s>\n", current->name);
		printf("1 - md\n2 - cd dir\n3 - cd..\n4 - tree\n5 - izlaz\n");
		printf("Odabir: ");
		scanf("%d", &choice);

		switch (choice) {
		case 1:
			printf("Naziv: ");
			scanf("%s", name);
			if (findDir(current, name) != NULL)
				printf("Direktorij vec postoji.\n");
			else if (md(current, name) != 0)
				printf("Greska pri alokaciji\n");
			break;

		case 2:
			printf("Naziv: ");
			scanf("%s", name);
			found = findDir(current, name);
			if (found == NULL)
				printf("Direktorij ne postoji.\n");
			else
				push(&head, found);
			break;

		case 3:
			if (head.next->next == NULL)		//head next je vrh stoga//
				printf("Vec ste u root direktoriju.\n");
			else
				pop(&head);
			break;
		
		case 4:
			printDir(root, 0);
			break;

		case 5:
			break;

		default:
			printf("Pogresan odabir.\n");
		}
	} while (choice != 5);

	freeTree(root); //oslobadja stablo//
	freeStack(&head);//ostali elementi//

	return 0;
}

dirPosition createDir(char* name) 
{
	dirPosition newDir = (dirPosition)malloc(sizeof(struct Directory));
	if (newDir == NULL)
		return NULL;

	strcpy(newDir->name, name);
	newDir->subdir = NULL;
	newDir->next = NULL;

	return newDir;
}
int md(dirPosition current, char* name)
{
	dirPosition newDir = createDir(name);
	if (newDir == NULL)
		return -1;

	newDir->next = current->subdir;
	current->subdir = newDir;

	return 0;
}
dirPosition findDir(dirPosition current, char* name)
{
	dirPosition p = current->subdir;

	while (p != NULL && strcmp(p->name, name) != 0)
		p = p->next;

	return p;
}
int push(stackPosition head, dirPosition dir)
{
	stackPosition newP = (stackPosition)malloc(sizeof(struct Stack));
	if (newP == NULL)
		return -1;

	newP->dir = dir;
	newP->next = head->next;
	head->next = newP;

	return 0;
}
int pop(stackPosition head)
{
	stackPosition p = head->next;
	
	if (p == NULL)
		return -1;

	head->next = p->next;
	free(p);

	return 0;
}
dirPosition top(stackPosition head)
{
	if (head->dir == NULL)
		return NULL;
	return head->next->dir;
}

int printDir(dirPosition current, int level)
{
	dirPosition p = current;
	int i = 0;

	if (p == NULL)
		return 0;

	for (i = 0; i < level; i++)
		printf("   ");
	printf("%s\n", p->name);

	p = p->subdir;
	while (p != NULL) {
		printDir(p, level + 1);
		p = p->next;
	}
	return 0;
}
int freeTree(dirPosition current)
{
	if (current == NULL)
		return 0;

	freeTree(current->subdir);
	freeTree(current->next);
	free(current);

	return 0;
}
int freeStack(stackPosition head)
{
	while (head->next != NULL)
		pop(head);

	return 0;
}
