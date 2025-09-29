#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <stdlib.h>


typedef struct FileProperties FP;
typedef struct TreeNode TreeNode;

struct FileProperties {
	int id;
	char* fileName;
	int size;
};

struct TreeNode {
	FP file;
	TreeNode* left;
	TreeNode* right;
};


void printFile(FP fp)
{
	printf("%d  %d  : %s\n", fp.size, fp.id, fp.fileName);
}

void printTree(TreeNode *treeNode,int space)
{
	if(treeNode)
	{
		space += 10;
		printTree(treeNode->right, space);

		printf("\n");
		for (int i = 10; i < space; i++)
			printf(" ");

		printf("%d", treeNode->file.id);

		printTree(treeNode->left, space);
	}
}

void insertTreeNode(TreeNode** treeNode, FP FileProperties)
{
	if (*treeNode)
	{
		if ((*treeNode)->file.id < FileProperties.id)
			insertTreeNode(&(*treeNode)->right, FileProperties);
		else
			insertTreeNode(&(*treeNode)->left, FileProperties);
	}
	else
	{
		TreeNode* new = malloc(sizeof(TreeNode));
		new->file = FileProperties;
		new->left = NULL;
		new->right = NULL;
		*treeNode = new;
	}
}


FP readOneFile(FILE* f)
{
	FP fp;
	char buffer[100];
	fgets(buffer, 100, f);
	char* data = NULL;
	
	data = strtok(buffer, ",");
	fp.id = atoi(data);

	data = strtok(NULL, ",");
	fp.fileName = malloc((strlen(data) + 1) * sizeof(char));
	strcpy(fp.fileName, data);

	data = strtok(NULL, ",");
	fp.size = atoi(data);

	return fp;
	
}

void readfromFile(char* fileName, TreeNode** treeNode) {
	FILE* f = fopen(fileName, "r");
	while (!feof(f))
		insertTreeNode(treeNode, readOneFile(f));

}

void inOrderTraversal(TreeNode* treeNode)
{
	if (treeNode)
	{
		inOrderTraversal(treeNode->left);
		printFile(treeNode->file);
		inOrderTraversal(treeNode->right);
	}
}

void PreOrderTraversal(TreeNode* treeNode)
{
	if(treeNode)
	{
		printFile(treeNode->file);
		PreOrderTraversal(treeNode->left);
		PreOrderTraversal(treeNode->right);
	}
}

void PostOrderTraversal(TreeNode* treeNode)
{
	if (treeNode)
	{
		PostOrderTraversal(treeNode->right);
		PostOrderTraversal(treeNode->left);
		printFile(treeNode->file);
	}
}

FP searchInTree(TreeNode* treeNode, int id)
{
	if (treeNode)
	{
		if (treeNode->file.id == id)
			return treeNode->file;
		if (id > treeNode->file.id)
			return searchInTree(treeNode->right,id);
		else
		{
			return searchInTree(treeNode->left, id);
		}

	}
	else
	{
		FP err = { .id= 0, .fileName = "ERROR", .size = 0};
		return err;
	}

}


int main()
{
	TreeNode* tree = NULL;
	readfromFile("files.txt", &tree);
	printTree(tree, 10);

	printf("\n\n\n");

	FP fp = searchInTree(tree, 10);
	printFile(fp);

	printf("\n\n\n");

	PostOrderTraversal(tree);

	return 0;
}