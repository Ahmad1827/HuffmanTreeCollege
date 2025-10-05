// ARNAOUTE Ahmad - 314CD
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 Copyright 2025 ARNAOUTE Ahmad
 */

// Definire structuri

typedef struct {
    int data1;
    char *data2;
    int id;
    int parent_id;
    int legatura;
}ItemType;

typedef struct node {
    ItemType value;
    int level;
    struct node *left;
    struct node *right;
} TreeNode, *Tree;

typedef struct heap {
    long maxHeapSize;
    long size;
    ItemType *elem;
} PriQueue, *APriQueue;

// functii Heap si Arbori

PriQueue* makeQueue(int maxHeapSize) {
    PriQueue* queue = (PriQueue *)malloc(sizeof(PriQueue));
    queue->maxHeapSize = maxHeapSize;
    queue->size = 0;
    queue->elem = malloc(maxHeapSize * sizeof(ItemType));
    return queue;
}

int compare(const void *a, const void *b, ItemType x1, ItemType x2) {
    int *pa, *pb;
    pa = (int*) a;
    pb = (int*) b;
    if (*pa < *pb) {
        return -1;
    } else if (*pa > *pb) {
        return 1;
    } else {
        if (strcmp(x1.data2, x2.data2) < 0) {
            return -1;
        } else {
            return 1;
        }
    }
    return 0;
}

void siftUp_arbore(APriQueue h, int idx) {
    while (idx >= 1 && compare(&h->elem[(idx - 1) / 2], &h->elem[idx],
        h->elem[(idx - 1) / 2], h->elem[idx]) < 0) {
        ItemType aux = h->elem[(idx - 1) / 2];
        h->elem[(idx - 1) / 2] = h->elem[idx];
        h->elem[idx] = aux;
        idx = (idx - 1) / 2;
    }
}

void insert_heap_arbore(PriQueue *h, ItemType x) {
    if (h->size == h->maxHeapSize) {
        h->maxHeapSize *= 2;
        h->elem = realloc(h->elem, h->maxHeapSize * sizeof(ItemType));
    }
    h->elem[h->size] = x;
    siftUp_arbore(h, h->size);
    h->size++;
}


void siftUp(APriQueue h, int idx) {
    while (idx >= 1 && compare(&h->elem[idx - 1], &h->elem[idx],
        h->elem[idx - 1], h->elem[idx]) < 0) {
        ItemType aux = h->elem[idx - 1];
        h->elem[idx - 1] = h->elem[idx];
        h->elem[idx] = aux;
        idx = idx - 1;
    }
}

void insert_heap(PriQueue *h, ItemType x) {
    if (h->size == h->maxHeapSize) {
        h->maxHeapSize *= 2;
        h->elem = realloc(h->elem, h->maxHeapSize * sizeof(ItemType));
    }
    h->elem[h->size] = x;
    siftUp(h, h->size);
    h->size++;
}

Tree createTree(ItemType value) {
    Tree root = malloc(sizeof(TreeNode));
    root->value.data1 = value.data1;
    root->value.data2 = malloc(200 * sizeof(char));
    strcpy(root->value.data2, value.data2);
    root->left = NULL;
    root->right = NULL;
    return root;
}



void findancestor(Tree arbore, char *nume_sat, int *found) {
    if (!arbore || *found == 1) {
        return;
    }
    if (strcmp(arbore->value.data2, nume_sat) == 0) {
        *found = 1;
        return;
    }
    findancestor(arbore->left, nume_sat, found);
    if (*found) {
        return;
    }
    findancestor(arbore->right, nume_sat, found);
    if (*found) {
        return;
    }
}

int height(Tree arbore) {
    if (!arbore) {
        return 0;
    }
    int l = height(arbore->left);
    int r = height(arbore->right);

    if (l > r) {
        return l + 1;
    } else {
        return r + 1;
    }
}

void levelorder(Tree arbore, int level, FILE *write, int *cnt) {
    if (!arbore) {
        return;
    }
    if (level == 1) {
        if (*cnt != 0) {
            fprintf(write, " ");
        }
        *cnt = 1;
        fprintf(write, "%d-%s", arbore->value.data1, arbore->value.data2);
    } else if (level > 1) {
        levelorder(arbore->left, level - 1, write, cnt);
        levelorder(arbore->right, level - 1, write, cnt);
    }
}

void levelorder_noprint(Tree iter, Tree arbore, int *found, int *found2,
    char *nume1, char *nume2, int level, int real_level,
    FILE *write, char *nume_final) {
    if (!iter) {
        return;
    }
    if (level == 1) {
        findancestor(iter, nume1, found);
        findancestor(iter, nume2, found2);
        if (*found2 == 1 && *found == 1) {
            strcpy(nume_final, iter->value.data2);
        }
        *found2 = 0;
        *found = 0;
    } else if (level > 1) {
        levelorder_noprint(iter->left, arbore, found,
            found2, nume1, nume2, level - 1,
            real_level, write, nume_final);
        levelorder_noprint(iter->right, arbore, found,
            found2, nume1, nume2, level - 1,
            real_level, write, nume_final);
    }
}

void freeTree(Tree root) {
    if (!root) {
        return;
    }
    freeTree((root->left));
    freeTree((root)->right);
    free(root->value.data2);
    free(root);
}

Tree constr_arbore(FILE * read, PriQueue *heap_fn, PriQueue *arbore_fn) {
    Tree arbore;
    for (int i = 0; i < heap_fn->size; ++i) {
        heap_fn->elem[i].id = i;
        heap_fn->elem[i].legatura = 0;
    }
    while (heap_fn->size > 1) {
        ItemType nf_x;
        nf_x.data2 = malloc(301 * sizeof(char));
        nf_x.data1 = heap_fn->elem[heap_fn->size - 1].data1
        + heap_fn->elem[heap_fn->size - 2].data1;
        strcpy(nf_x.data2, heap_fn->elem[heap_fn->size - 1].data2);
        strcat(nf_x.data2, heap_fn->elem[heap_fn->size - 2].data2);
        nf_x.id = heap_fn->size;
        nf_x.legatura = 1;
        heap_fn->elem[heap_fn->size - 1].parent_id = nf_x.id;
        heap_fn->elem[heap_fn->size - 2].parent_id = nf_x.id;
        insert_heap(arbore_fn, heap_fn->elem[heap_fn->size - 1]);
        insert_heap(arbore_fn, heap_fn->elem[heap_fn->size - 2]);
        insert_heap(heap_fn, nf_x);
        heap_fn->size -= 2;
    }
    if (heap_fn->size == 1) {
        heap_fn->elem[0].parent_id = -1;
        insert_heap(arbore_fn, heap_fn->elem[0]);
        heap_fn->size--;
    }
    arbore = NULL;
    Tree *miniarb = malloc(arbore_fn->size * sizeof(Tree));
    for (int i = 0; i < arbore_fn->size; ++i) {
        miniarb[i] = malloc(sizeof(TreeNode));
        miniarb[i]->value = arbore_fn->elem[i];
        miniarb[i]->left = miniarb[i]->right = NULL;
    }
    int level_cnt = 1;
    int change_lvl_cnt = 1;
    int i;
    for (i = 0; i < arbore_fn->size; ++i) {
        int parent_id = arbore_fn->elem[i].parent_id;
        if (parent_id == -1) {
            arbore = miniarb[i];
        } else {
            int ajut_id;
            for (int j = 0; j < arbore_fn->size; ++j) {
                if (arbore_fn->elem[j].id == parent_id) {
                    ajut_id = j;
                    break;
                }
            }
            Tree parent = miniarb[ajut_id];
            if (!parent->right) {
                parent->right = miniarb[i];
            } else if (!parent->left) {
                parent->left = miniarb[i];
            }
        }
    }
    arbore = miniarb[0];
    free(miniarb);
    return arbore;
}

void findresp(Tree arbore, char *resp, int *cnt, char *nume_sat, int *found) {
    if (!arbore || *found == 1) {
        return;
    }
    if (strcmp(arbore->value.data2, nume_sat) == 0) {
        *found = 1;
        return;
    }
    resp[*cnt] = '0';
    (*cnt)++;
    findresp(arbore->left, resp, cnt, nume_sat, found);
    if (*found) {
        return;
    }
    (*cnt)--;
    resp[*cnt] = '1';
    (*cnt)++;
    findresp(arbore->right, resp, cnt, nume_sat, found);
    if (*found) {
        return;
    }
    (*cnt)--;
}

void find_lca(Tree arbore, FILE *read, FILE *write, char *rasp) {
    int nr_sat4;
    Tree iter = arbore;
    fscanf(read, "%d", &nr_sat4);
    int final_parent_id = 0;
    char *nume_ant = malloc(300 * sizeof(char));
    fscanf(read, "%s", nume_ant);
    int found = 0;
    char *nume_final = malloc(300 * sizeof(char));
    for (int i = 2; i <= nr_sat4; ++i) {
        char *nume_sat4 = malloc(300 * sizeof(char));
        int found2 = 0;
        fscanf(read, "%s", nume_sat4);
        int height_arbore = height(arbore);
        for (int i = 1; i < height_arbore; ++i) {
            iter = arbore;
            found = 0;
            found2 = 0;
            levelorder_noprint(iter, arbore, &found, &found2, nume_ant,
                nume_sat4, i, i, write, nume_final);
        }
        strcpy(nume_ant, nume_final);
        /*
            vreau sa trec prin toate nodurile din arbore si sa vad
            cat de jos pot sa ma duc ca findancestor(...) sa dea found = 1 pt
            ambele (si anterior si curent, anterior o sa devina cel mai apropiat
            parinte pt cele doua curente). deci ma gandeam sa fac un while
            find ancestor din ambele dau 1 (poate ma foloses de acel level order)
        */
        free(nume_sat4);
    }
    free(nume_ant);
    strcpy(rasp, nume_final);
    free(nume_final);
}

// Main

int main(int argc, char *argv[]) {
    // argv[1] este -c*
    FILE *read, *write;
    read = fopen(argv[2], "r");
    write = fopen(argv[3], "w");
    int cerinta = argv[1][2] - '0';
    // fprintf(write, "%d\n", cerinta);
    int nr_sat;
    Tree arbore;
    PriQueue *heap_fn, *arbore_fn;
    heap_fn = makeQueue(200);
    arbore_fn = makeQueue(200);
    fscanf(read, "%d", &nr_sat);
    for (int i = 1; i <= nr_sat; ++i) {
        int frecv;
        char *nume = malloc(16 * sizeof(char));
        fscanf(read, "%d", &frecv);
        fscanf(read, "%s", nume);
        ItemType nf_x;
        nf_x.data1 = frecv;
        nf_x.data2 = malloc(16 * sizeof(char));
        strcpy(nf_x.data2, nume);
        insert_heap(heap_fn, nf_x);
        free(nume);
    }
    arbore = constr_arbore(read, heap_fn, arbore_fn);
    if (cerinta == 1) {
        int maxlevel = height(arbore);
        for (int i = 1; i <= maxlevel; ++i) {
            int cnt = 0;
            levelorder(arbore, i, write, &cnt);
            fprintf(write, "\n");
        }

    } else if (cerinta == 2) {
        int nr_codif;
        fscanf(read, "%d", &nr_codif);
        for (int i = 1; i <= nr_codif; ++i) {
            char *codif = malloc(1000 * sizeof(char));
            fscanf(read, "%s", codif);
            Tree iter = arbore;
            for (int j = 0; j < strlen(codif); ++j) {
                if (codif[j] == '0') {
                    if (!iter->left) {
                        if (iter->value.legatura == 0) {
                            fprintf(write, "%s ", iter->value.data2);
                        }
                        j--;
                        iter = arbore;
                    } else {
                        iter = iter->left;
                        if (j == strlen(codif) - 1) {
                            if (iter->value.legatura == 0) {
                                fprintf(write, "%s ", iter->value.data2);
                            }
                        }
                    }
                } else {
                    if (!iter->right) {
                        if (iter->value.legatura == 0) {
                            fprintf(write, "%s ", iter->value.data2);
                        }
                        j--;
                        iter = arbore;
                    } else {
                        iter = iter->right;
                        if (j == strlen(codif) - 1) {
                            if (iter->value.legatura == 0) {
                                fprintf(write, "%s ", iter->value.data2);
                            }
                        }
                    }
                }
            }
            fprintf(write, "\n");
            free(codif);
        }
    } else if (cerinta == 3) {
        int nr_sateliti;
        fscanf(read, "%d", &nr_sateliti);
        for (int i = 1; i <= nr_sateliti; ++i) {
            char *nume_sat = malloc(30 * sizeof(char));
            fscanf(read, "%s", nume_sat);
            char *resp = malloc(1000 * sizeof(char));
            Tree iter = arbore;
            int cnt = 0;
            int found = 0;
            findresp(iter, resp, &cnt, nume_sat, &found);
            resp[cnt] = '\0';
            fprintf(write, "%s", resp);
            free(resp);
            free(nume_sat);
        }
        fprintf(write, "\n");
    } else if (cerinta == 4) {
        char *rasp = malloc(300 * sizeof(char));
        find_lca(arbore, read, write, rasp);
        fprintf(write, "%s\n", rasp);
        free(rasp);
    }
    freeTree(arbore);
    free(heap_fn->elem);
    free(heap_fn);
    free(arbore_fn->elem);
    free(arbore_fn);
    // inchidem fisierele
    fclose(read);
    fclose(write);
    return 0;
}
