/* data.txt에서 n과 n개의 정수를 읽어 이진 탐색 트리에 삽입(중복 키는 무시)한 뒤
   중위·전위·후위 순회 결과와 노드 수를 출력한다. */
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

TreeNode *insert_node(TreeNode *node, int key)
{
    if (node == NULL) return new_node(key);
    if (key < node->key)
        node->left = insert_node(node->left, key);
    else if (key > node->key)
        node->right = insert_node(node->right, key);
    return node;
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

void postorder(TreeNode *node)
{
    if (node == NULL) return;
    postorder(node->left);
    postorder(node->right);
    printf("%d ", node->key);
}

int count_nodes(TreeNode *node)
{
    if (node == NULL) return 0;
    return 1 + count_nodes(node->left) + count_nodes(node->right);
}

void free_tree(TreeNode *node)
{
    if (node == NULL) return;
    free_tree(node->left);
    free_tree(node->right);
    free(node);
}

int main(void)
{
    FILE *fp;
    TreeNode *root = NULL;
    int n, i, key;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다\n");
        return 1;
    }
    if (fscanf(fp, "%d", &n) != 1) {
        fclose(fp);
        return 1;
    }
    for (i = 0; i < n; i++) {
        if (fscanf(fp, "%d", &key) != 1) break;
        root = insert_node(root, key);
    }
    fclose(fp);

    printf("inorder: ");
    inorder(root);
    printf("\npreorder: ");
    preorder(root);
    printf("\npostorder: ");
    postorder(root);
    printf("\nnodes: %d (duplicates ignored: %d)\n", count_nodes(root), n - count_nodes(root));
    free_tree(root);
    return 0;
}
