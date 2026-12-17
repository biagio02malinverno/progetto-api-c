#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum Color{
    red=1, black=0
}Color;

typedef struct Node
{
    int key;
    struct Tree* automobili;
    struct Node* left;
    struct Node* right;
    struct Node* p;
    struct Node* prevInSearch;
    int visited;
    Color color;
}Node;

typedef struct Tree{
    Node* root;
    Node* nil;
}Tree;

typedef struct ListNode{
    Node* key;
    struct ListNode* next;
    struct ListNode* prev;
}ListNode;

typedef struct List{
    ListNode* head;
    ListNode* tail;
    int size;
}List;



void leftRotate(Tree* T, Node* x);
void rightRotate(Tree* T, Node* x);
Node* cerca_albero(Tree* T, Node* x, int key);
Node* crea_nodo(Tree* T, int key);
Node* successor(Tree* T, Node* x);
Node* minimum(Tree* T, Node* x);
void insert(Tree* T, Node* z);
void insertFixup(Tree* t, Node *z);
Tree* crea_albero();

Node* delete(Tree* T, Node* z);
void deleteFixup(Tree* T, Node* x);
void reset(Tree* T, Node* x);
Node *predecessor(Tree *T, Node *x);
Node *max(Tree *T, Node *x);
void libera_albero(Tree* T, Node* x);
List* newList();
void pushRight(List* l, Node* k);
Node *popLeft(List *l);
Node* popMid(List* l, ListNode* x);

List *newList() {
    List* l = malloc(sizeof(List));
    l->head = NULL; l->tail=NULL; l->size = 0;
    return l;
}

void pushRight(List *l, Node* k) {
    ListNode *x = malloc(sizeof(ListNode));

    x->key=k; x->next = NULL;
    if(l->size == 0){
        l->head = x;
        x->prev = l->tail;
    }
    else {
        l->tail->next = x;
        x->prev = l->tail;
    }

    l->tail = x;
    l->size++;
}

Node *popLeft(List *l) {
    if(l->size==0)
        return NULL;
    
    ListNode *x = l->head; Node* y = x->key;
    if(l->size == 1) {
        l->head = NULL;
        l->tail = NULL;
    }
    else{
        x->next->prev = NULL;
        l->head = x->next;
    }
    free(x); l->size--;
    return y;
}

Node *popMid(List *l, ListNode* x){
    if(l->size==0)
        return NULL;
    
    if(x->prev!=NULL){
        x->prev->next = x->next;
    }
    else{
        if(x->next!=NULL)
            l->head = x->next;
        else
            l->head = NULL;
    }
    if(x->next!=NULL){
        x->next->prev = x->prev;
    }
    else{
        if(x->prev!=NULL)
            l->tail = x->prev;
        else
            l->tail = NULL;
    }

    l->size--;
    Node* a = x->key;
    free(x);

    return a;
}

Tree* crea_albero(){
    Tree* T = malloc(sizeof(Tree));
    Node *nil = malloc(sizeof(Node));
    nil->p=nil; nil->right=nil; nil->left=nil; nil->color=black; nil->key=0;
    T->nil = nil;
    T->root = nil;
    return T;
}

Node *crea_nodo(Tree *T, int key) {
    Node* x = malloc(sizeof(Node));
    x->p=T->nil; x->right=T->nil; x->left=T->nil;
    x->key = key; x->visited= 0;
    x->automobili = NULL;
    return x;
}

Node *cerca_albero(Tree *T, Node *x, int key) {
    if(x == T->nil || key == x->key)
        return x;
    if(key < x->key)
        return cerca_albero(T, x->left, key);
    return cerca_albero(T, x->right, key);
}

void leftRotate(Tree* T, Node* x){
    Node* y = x->right;
    x->right = y->left;
    if (y->left != T->nil)
        y->left->p = x;
    y->p = x->p;

    if (x->p == T->nil)
        T->root = y;    
    else if(x==x->p->left)
        x->p->left = y;
    else
        x->p->right = y;

    y->left = x; 
    x->p = y;
}

void rightRotate(Tree* T, Node* x){
    Node* y = x->left;
    x->left = y->right;
    if (y->right != T->nil)
        y->right->p = x;
    y->p = x->p;

    if (x->p == T->nil)
        T->root = y;
    else if(x==x->p->right)
        x->p->right = y;
    else
        x->p->left = y;

    y->right = x;
    x->p = y;
}

void insert(Tree* T, Node* z){
    Node* y = T->nil;
    Node* x = T->root;
    while(x != T->nil){
        y = x;
        if (z->key < x->key)
            x = x->left;
        else 
            x = x->right;
    }
    
    z->p = y;
    if (y == T->nil)
        T->root = z;
    else if (z->key < y->key)
        y->left = z;
    else 
        y->right = z;
    z->left = T->nil;
    z->right = T->nil;
    z->color = red;
    insertFixup(T, z);
}

void insertFixup(Tree* T, Node *z){
    if (z == T->root)
        T->root->color = black;
    else {
        Node *x = z->p, *y;
        if (x->color == red){
            if (x == x->p->left) {
                y = x->p->right;
                if (y->color == red){
                    x->color = black;
                    y->color = black;
                    x->p->color = red;
                    insertFixup(T,x->p);
                }
                else {
                    if (z == x->right) {
                        z = x;
                        leftRotate(T, z);
                        x = z->p;
                    }
                    x->color = black;
                    x->p->color = red;
                    rightRotate(T, x->p);
                }
            }
            else{
                y = x->p->left;
                if (y->color == red){
                    x->color = black;
                    y->color = black;
                    x->p->color = red;
                    insertFixup(T,x->p);
                }
                else {
                    if(z == x->left) {
                        z = x;
                        rightRotate(T, z);
                        x = z->p;
                    }
                    x->color = black;
                    x->p->color = red;
                    leftRotate(T, x->p);
                }
            }
        }
    }
}

Node *minimum(Tree *T, Node *x) {
    while(x->left != T->nil)
        x=x->left;
    return x;
}

Node *successor(Tree *T, Node *x) {
    if(x->right!=T->nil)
        return minimum(T, x->right);
    Node* y=x->p;
    while(y!=T->nil && x==y->right){
        x=y;
        y=y->p;
    }
    return y;
}

Node *predecessor(Tree *T, Node *x) {
    if(x->left!=T->nil)
        return max(T, x->left);
    Node* y=x->p;
    while(y!=T->nil && x==y->left){
        x=y;
        y=y->p;
    }
    return y;
}


Node *delete(Tree *T, Node *z) {
    Node* y;
    if (z->left == T->nil || z->right == T->nil)
        y = z;
    else
        y = successor(T, z);
    Node* x;

    

    if (y->left != T->nil)
        x = y->left;
    else
        x = y->right;
    x->p = y->p;
    if (y->p == T->nil)
        T->root = x;
    else if (y == y->p->left)
        y->p->left = x;
    else
        y->p->right = x;

    if (y != z){
        z->key = y->key;
        if(z->automobili!=NULL)
            libera_albero(z->automobili, z->automobili->root);
        z->automobili = y->automobili;
    }
    else{
        if(y->automobili!=NULL)
            libera_albero(y->automobili, y->automobili->root);
    }
    if (y->color == black)
        deleteFixup(T,x);

    free(y);
    return y;
}

void libera_albero(Tree* T, Node* x){
    if(x==T->nil)
        return;
    
    libera_albero(T, x->right);
    libera_albero(T, x->left);
    free(x);
}

void deleteFixup(Tree *T, Node *x) {
    if(x->color == red || x->p == T->nil)
        x->color = black;
    else if (x == x->p->left) {
        
        Node *w = x->p->right;
        if (w->color == red) {
            w->color = black;
            x->p->color = red;
            leftRotate(T, x->p);
            w = x->p->right;
        }
        if (w->left->color == black && w->right->color == black) {
            w->color = red;
            deleteFixup(T, x->p);
        }
        else {
            if (w->right->color == black) {
                w->left->color = black;
                w->color = red;
                rightRotate(T, w);
                w = x->p->right;
            }
            w->color = x->p->color;
            x->p->color = black;
            w->right->color = black;
            leftRotate(T, x->p);
        }
    }
    else{
        Node *w = x->p->left;
        if (w->color == red) {
            w->color = black;
            x->p->color = red;
            rightRotate(T, x->p);
            w = x->p->left;
        }
        if (w->right->color == black && w->left->color == black) {
            w->color = red;
            deleteFixup(T, x->p);
        }
        else {
            if (w->left->color == black) {
                w->right->color = black;
                w->color = red;
                leftRotate(T, w);
                w = x->p->left;
            }
            w->color = x->p->color;
            x->p->color = black;
            w->left->color = black;
            rightRotate(T, x->p);
        }
    }
}

void reset(Tree *T, Node* x) {
    if(x==T->nil)
        return;
    x->visited = 0;
    x->prevInSearch = NULL;
    reset(T, x->right);
    reset(T, x->left);
}

Node *max(Tree *T, Node *x) {
    while(x->right != T->nil)
        x=x->right;
    return x;
}

void aggiungi_stazione(Tree* T, int* richieste, int dim){
    if(cerca_albero(T, T->root, richieste[0])!=T->nil){
        printf("non aggiunta\n");
        return;
    }

    Node* nuovaStazione = crea_nodo(T, richieste[0]);
    Tree* M = crea_albero();
    for(int i=2; i<richieste[1]+2; i++){
        Node* x = crea_nodo(M, richieste[i]);
        insert(M, x);
    }
    nuovaStazione->automobili = M;
    insert(T, nuovaStazione);
    printf("aggiunta\n");
}

void aggiungi_macchina(Tree* T, int* richieste){
    Node* x = cerca_albero(T, T->root, richieste[0]);
    if(x==T->nil){
        printf("non aggiunta\n");
        return;
    }
    Node* macchina = crea_nodo(x->automobili, richieste[1]);
    insert(x->automobili, macchina);
    printf("aggiunta\n");
}

void demolisci_stazione(Tree* T, int* richieste){
    Node* x = cerca_albero(T, T->root, richieste[0]);
    if(x==T->nil){
        printf("non demolita\n");
        return;
    }
    delete(T, x);
    printf("demolita\n");
}

void rottama_macchina(Tree* T, int* richieste){
    Node* x = cerca_albero(T, T->root, richieste[0]);
    if(x==T->nil){
        printf("non rottamata\n");
        return;
    }
    Node* y = cerca_albero(x->automobili, x->automobili->root, richieste[1]);
    if(y==x->automobili->nil){
        printf("non rottamata\n");
        return;
    }
    delete(x->automobili, y);
    printf("rottamata\n");
}

void pianifica_percorso(Tree* T, int* richieste){
    int avanti = (richieste[1]>richieste[0]) ? 1:0;
    reset(T, T->root);
    Node *inizio = cerca_albero(T, T->root, richieste[0]);
    List *l = newList();
    pushRight(l, inizio);
    int found = 0; Node* x;
    ListNode* toPop = l->tail;

    while(l->size!=0){
        if(toPop==NULL)
            toPop = l->tail;
        if(avanti)
            x=popLeft(l);
        else
            x = popMid(l, toPop);
        toPop = toPop->prev;
        
        if(x->key==richieste[1]) {
            found=1;
            break;
        }

        int autonomia = max(x->automobili, x->automobili->root)->key;
        Node* y = (avanti)? successor(T, x) : predecessor(T, x);
        
        while (y!=T->nil && ((y->key>=x->key-autonomia && !avanti) || (y->key<=x->key+autonomia && avanti)) ){
            if(y->visited){
                y = (avanti)? successor(T, y) : predecessor(T, y);
                continue;
            }
            y->prevInSearch = x;
            y->visited = 1;
            pushRight(l, y);
            y = (avanti)? successor(T, y) : predecessor(T, y);
        }
    }
    free(l);

    if(found){
        int tappe[1000]; int i=0;
        while (x!=NULL){
            tappe[i++] = x->key; x = x->prevInSearch;
        }
        for(int j=i-1; j>0; j--)
            printf("%d ", tappe[j]);
        printf("%d\n", tappe[0]);
    } else
        printf("nessun percorso\n");
}

int main(){
    Tree* T=crea_albero();

    while(1){
        int i=0, c=0, dim=0;
        char comando[25];
        int richieste[515];

        char lista[10000];
        while (((lista[i]=(char)getchar())!=EOF) && (lista[i]!='\n')){
            i++;
        }
        lista[i]='\0';

        if(lista[0]=='\0'){
            break;
        }

        for(int j=0;j<i;j++)
        {
            if(c==0){
                if(lista[j]==32){
                    c=1;
                    comando[j]='\0';
                }else{
                    comando[j]=lista[j];
                }
            }else{
                if(lista[j]!=32){
                    int num=0;

                    while (lista[j]<58 && lista[j]>47)
                    {
                        num=num*10+(lista[j]-48);
                        j++;
                    }
                    richieste[dim]=num; dim++;
                }
            }
        }
        if(strcmp(comando,"aggiungi-stazione")==0){
            aggiungi_stazione(T, richieste, dim);
        }else if (strcmp(comando,"aggiungi-auto")==0){
            aggiungi_macchina(T ,richieste);
        }else if (strcmp(comando,"demolisci-stazione")==0){
            demolisci_stazione(T,richieste);
        }else if (strcmp(comando,"rottama-auto")==0){
            rottama_macchina(T,richieste);
        }else if (strcmp(comando,"pianifica-percorso")==0){
            pianifica_percorso(T, richieste);
        }
    }

    return 0;
}