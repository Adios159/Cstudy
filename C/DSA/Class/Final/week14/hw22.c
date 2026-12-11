// data.txt의 명령을 읽어 영어 단어와 뜻을 AVL 트리에 삽입('i')하거나 탐색('s')하는 영한 사전 프로그램이다.
// 삽입 시 높이와 균형 인수를 갱신하고 LL/RR/LR/RL 회전으로 트리 균형을 유지한다.
// 탐색 결과를 출력하고 마지막에 AVL 트리 구조를 옆으로 눕힌 형태로 출력한다.
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char word[50];
    char meaning[50];
    int height;
    struct Node *left, *right;
} Node;

int height(Node *n) {
    return n ? n->height : 0;
}

int max(int a, int b) {
    return a > b ? a : b;
}

void update_height(Node *n) {
    n->height = max(height(n->left), height(n->right)) + 1;
}

int balance_factor(Node *n) {
    return n ? height(n->left) - height(n->right) : 0;
}

// 오른쪽 회전 (LL)
Node *rotate_right(Node *p) {
    Node *c = p->left;
    p->left = c->right;
    c->right = p;
    update_height(p);
    update_height(c);
    return c;
}

// 왼쪽 회전 (RR)
Node *rotate_left(Node *p) {
    Node *c = p->right;
    p->right = c->left;
    c->left = p;
    update_height(p);
    update_height(c);
    return c;
}

Node *create_node(char *word, char *meaning) {
    Node *n = (Node *)malloc(sizeof(Node));
    strcpy(n->word, word);
    strcpy(n->meaning, meaning);
    n->height = 1;
    n->left = n->right = NULL;
    return n;
}

Node *insert(Node *root, char *word, char *meaning) {
    if (root == NULL) {
        return create_node(word, meaning);
    }

    int cmp = strcmp(word, root->word);
    if (cmp < 0) {
        root->left = insert(root->left, word, meaning);
    } else if (cmp > 0) {
        root->right = insert(root->right, word, meaning);
    } else {
        return root; // 중복 단어는 무시
    }

    update_height(root);
    int bf = balance_factor(root);

    if (bf > 1) {
        if (balance_factor(root->left) < 0) {      // LR
            root->left = rotate_left(root->left);
        }
        return rotate_right(root);                 // LL
    }
    if (bf < -1) {
        if (balance_factor(root->right) > 0) {     // RL
            root->right = rotate_right(root->right);
        }
        return rotate_left(root);                  // RR
    }
    return root;
}

Node *search(Node *root, char *word) {
    while (root) {
        int cmp = strcmp(word, root->word);
        if (cmp == 0) return root;
        root = cmp < 0 ? root->left : root->right;
    }
    return NULL;
}

// 오른쪽 -> 루트 -> 왼쪽 순으로 방문하여 90도 회전된 트리를 출력
void print_tree(Node *n, int depth) {
    if (n == NULL) return;
    print_tree(n->right, depth + 1);
    for (int i = 0; i < depth; i++) printf("\t");
    printf("%s-%s|\n", n->word, n->meaning);
    print_tree(n->left, depth + 1);
}

void free_tree(Node *n) {
    if (n == NULL) return;
    free_tree(n->left);
    free_tree(n->right);
    free(n);
}

int main(void) {
    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        exit(1);
    }

    Node *root = NULL;
    char cmd[10], word[50], meaning[50];

    while (fscanf(fp, "%s", cmd) == 1) {
        if (cmd[0] == 'i') {
            if (fscanf(fp, "%s %s", word, meaning) != 2) break;
            root = insert(root, word, meaning);
        } else if (cmd[0] == 's') {
            if (fscanf(fp, "%s", word) != 1) break;
            printf("\n< %s의 의미 탐색 >\n", word);
            Node *found = search(root, word);
            if (found) {
                printf("%s-%s\n", found->word, found->meaning);
            } else {
                printf("%s: 찾을 수 없음\n", word);
            }
        }
    }
    fclose(fp);

    printf("\n< AVL 트리 출력 >\n\n");
    // 루트 줄에만 "Root ->" 를 붙이기 위해 루트는 별도 처리
    if (root) {
        print_tree(root->right, 1);
        printf("Root ->\t%s-%s|\n", root->word, root->meaning);
        print_tree(root->left, 1);
    }

    free_tree(root);
    return 0;
}
