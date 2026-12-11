/* data.txt의 명령 목록(I 키 = 삽입, D 키 = 삭제, S 키 = 탐색)을 파일 끝까지 읽어 처리하고
   명령마다 결과를 출력한다. 삭제는 오른쪽 서브트리의 최솟값(후계자)으로 대체한다. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode {
    int key;
    struct TreeNode *left, *right;
} TreeNode;

TreeNode *new_node(int key)
{
    TreeNode *node = (TreeNode *)malloc(sizeof(TreeNode));
    node->key = key;
    node->left = node->right = NULL;
    return node;
}

TreeNode *search(TreeNode *node, int key)
{
    while (node != NULL) {
        if (key == node->key) return node;
        else if (key < node->key) node = node->left;
        else node = node->right;
    }
    return NULL;
}

TreeNode *insert_node(TreeNode *node, int key)
{
    if (node == NULL) return new_node(key);
    if (key < node->key)
        node->left = insert_node(node->left, key);
    else if (key > node->key)
        node->right = insert_node(node->right, key);
    return node;
}

TreeNode *min_value_node(TreeNode *node)
{
    TreeNode *current = node;
    while (current->left != NULL)
        current = current->left;
    return current;
}

TreeNode *delete_node(TreeNode *root, int key)
{
    TreeNode *temp;
    if (root == NULL) return root;
    if (key < root->key)
        root->left = delete_node(root->left, key);
    else if (key > root->key)
        root->right = delete_node(root->right, key);
    else {
        if (root->left == NULL) {
            temp = root->right;
            free(root);
            return temp;
        }
        if (root->right == NULL) {
            temp = root->left;
            free(root);
            return temp;
        }
        temp = min_value_node(root->right);
        root->key = temp->key;
        root->right = delete_node(root->right, temp->key);
    }
    return root;
}

void inorder(TreeNode *node)
{
    if (node == NULL) return;
    inorder(node->left);
    printf("%d ", node->key);
    inorder(node->right);
}

void preorder(TreeNode *node)
{
    if (node == NULL) return;
    printf("%d ", node->key);
    preorder(node->left);
    preorder(node->right);
}

int get_height(TreeNode *node)
{
    int l, r;
    if (node == NULL) return 0;
    l = get_height(node->left);
    r = get_height(node->right);
    return 1 + (l > r ? l : r);
}

int main(void)
{
    FILE *fp;
    TreeNode *root = NULL, *target;
    char cmd;
    int key;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    while (fscanf(fp, " %c %d", &cmd, &key) == 2) {
        if (cmd == 'I') {
            if (search(root, key) != NULL) {
                printf("I %d: duplicate\n", key);
            } else {
                root = insert_node(root, key);
                printf("I %d: inserted\n", key);
            }
        } else if (cmd == 'D') {
            target = search(root, key);
            if (target == NULL) {
                printf("D %d: not found\n", key);
            } else if (target->left == NULL && target->right == NULL) {
                printf("D %d: leaf\n", key);
                root = delete_node(root, key);
            } else if (target->left == NULL || target->right == NULL) {
                printf("D %d: one child\n", key);
                root = delete_node(root, key);
            } else {
                printf("D %d: two children (successor %d)\n", key, min_value_node(target->right)->key);
                root = delete_node(root, key);
            }
        } else if (cmd == 'S') {
            printf("S %d: %s\n", key, search(root, key) != NULL ? "found" : "not found");
        }
    }
    fclose(fp);

    printf("inorder: ");
    inorder(root);
    printf("\npreorder: ");
    preorder(root);
    printf("\nheight: %d\n", get_height(root));
    while (root != NULL)
        root = delete_node(root, root->key);
    return 0;
}
