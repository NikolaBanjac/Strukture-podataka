#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct tree* treePos;
typedef struct tree {
    int value;
    treePos left;
    treePos right;
} tree;
typedef struct queue* queuePos;
typedef struct queue {          /* red za level order */
    treePos node;
    queuePos next;
} queue;

treePos insertTree(treePos root, int value);
treePos delTree(treePos root, int value);
treePos findMin(treePos root);
treePos findTree(treePos root, int value);
void inorder(treePos root);
void preorder(treePos root);
void postorder(treePos root);
void levelOrder(treePos root);
treePos deleteAll(treePos root);
int enqueue(queuePos* head, queuePos* tail, treePos node);
treePos dequeue(queuePos* head, queuePos* tail);

int main(void)
{
    treePos root = NULL;
    treePos found = NULL;
    int choice = 0;
    int value = 0;

    do {
        printf("\n--- BINARNO STABLO PRETRAZIVANJA ---\n");
        printf("1 - Unos elementa\n");
        printf("2 - Inorder ispis\n");
        printf("3 - Preorder ispis\n");
        printf("4 - Postorder ispis\n");
        printf("5 - Level order ispis\n");
        printf("6 - Brisanje elementa\n");
        printf("7 - Pronalazenje elementa\n");
        printf("0 - Izlaz\n");
        printf("Odabir: ");
        if (scanf("%d", &choice) != 1) {
            printf("Neispravan unos!\n");
            break;
        }

        switch (choice) {
        case 1:
            printf("Unesite vrijednost: ");
            scanf("%d", &value);                //unos elementa//
            root = insertTree(root, value);
            break;
        case 2:
            printf("Inorder: ");
            inorder(root);
            printf("\n");                       //inorder ispis//
            break;
        case 3:
            printf("Preorder: ");
            preorder(root);
            printf("\n");                       //preorder ispis//
            break;
        case 4:
            printf("Postorder: ");
            postorder(root);
            printf("\n");                       //postorder ispis//
            break;
        case 5:
            printf("Level order: ");
            levelOrder(root);                   //level order ispis//
            printf("\n");
            break;
        case 6:
            printf("Unesite vrijednost za brisanje: ");
            scanf("%d", &value);                        //unos elementa za brisanje//
            root = delTree(root, value);
            break;
        case 7:
            printf("Unesite vrijednost za pretrazivanje: ");
            scanf("%d", &value);                                //unos elementa za pretrazivanje//
            found = findTree(root, value);
            if (found != NULL)
                printf("Element %d je pronaden (adresa: %p).\n", value, (void*)found);
            else
                printf("Element %d nije u stablu.\n", value);
            break;
        case 0:         //izlaz//
            break;
        default:
            printf("Nepoznata opcija!\n");
        }
    } while (choice != 0);

    root = deleteAll(root);

    return 0;
}

treePos insertTree(treePos root, int value)
{
    //a) prazno stablo - alocira novi cvor //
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
    // b) manji ide lijevo //
    else if (value < root->value) {
        root->left = insertTree(root->left, value);
    }
    // c) veci ide desno //
    else if (value > root->value) {
        root->right = insertTree(root->right, value);
    }
    // jednaka vrijednost - ne dodaje se duplikat //
    else {
        printf("Element %d vec postoji u stablu.\n", value);
    }

    return root;
}

treePos findMin(treePos root)
{
    if (root == NULL)
        return NULL;
    else if (root->left == NULL)        //vraca minimalni element tako sto stalno ide u lijevo dijete roditelja//
        return root;
    else
        return findMin(root->left);
}

treePos findTree(treePos root, int value)
{
    if (root == NULL)
        return NULL;
    else if (value < root->value)
        return findTree(root->left, value);
    else if (value > root->value)
        return findTree(root->right, value);
    else
        return root;
}

treePos delTree(treePos root, int value)
{
    treePos temp = NULL;

    // a) element nije pronaden //
    if (root == NULL) {
        printf("Element %d nije u stablu.\n", value);
        return NULL;
    }
    // b) trazi lijevo //
    else if (value < root->value) {
        root->left = delTree(root->left, value);
    }
    // c) trazi desno //
    else if (value > root->value) {
        root->right = delTree(root->right, value);
    }
    // d) pronadjen, ima oba djeteta //
    else if (root->left != NULL && root->right != NULL) {
        temp = findMin(root->right);
        root->value = temp->value;
        root->right = delTree(root->right, temp->value);
    }
    // e) pronadjen, ima 0 ili 1 dijete //
    else {
        temp = root;
        if (root->left == NULL)
            root = root->right;
        else
            root = root->left;
        free(temp);
    }

    return root;
}

void inorder(treePos root)
{
    if (root != NULL) {
        inorder(root->left);            //ide do krajnjeg lijevog elementa//
        printf("%d ", root->value);
        inorder(root->right);
    }
}

void preorder(treePos root)
{
    if (root != NULL) {
        printf("%d ", root->value);
        preorder(root->left);       //ispisuje roditelja pa djecu//
        preorder(root->right);
    }
}

void postorder(treePos root)
{
    if (root != NULL) {
        postorder(root->left);          //ispisuje djecu pa roditelja//
        postorder(root->right);
        printf("%d ", root->value);
    }
}

int enqueue(queuePos* head, queuePos* tail, treePos node)   
{
    queuePos q = (queuePos)malloc(sizeof(struct queue));
    if (q == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return -1;
    }
    q->node = node;
    q->next = NULL;

    if (*tail == NULL) {
        *head = q;
        *tail = q;
    }
    else {
        (*tail)->next = q;
        *tail = q;
    }
    return 0;
}

treePos dequeue(queuePos* head, queuePos* tail)
{
    queuePos temp = *head;
    treePos node = NULL;

    if (temp == NULL)
        return NULL;

    node = temp->node;
    *head = temp->next;
    if (*head == NULL)
        *tail = NULL;
    free(temp);

    return node;
}

void levelOrder(treePos root)
{
    queuePos head = NULL;
    queuePos tail = NULL;
    treePos current = NULL;

    if (root == NULL)
        return;

    enqueue(&head, &tail, root);        //stavlja korijen u red//

    while (head != NULL) {
        current = dequeue(&head, &tail);
        printf("%d ", current->value);

        if (current->left != NULL)
            enqueue(&head, &tail, current->left);
        if (current->right != NULL)                 //stavlja djecu u red//
            enqueue(&head, &tail, current->right);
    }
}

treePos deleteAll(treePos root) //oslobadja cijelo stablo//
{
    if (root != NULL) {
        root->left = deleteAll(root->left);
        root->right = deleteAll(root->right);
        free(root);
    }
    return NULL;
}