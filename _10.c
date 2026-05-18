#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 26

// Trie Node
struct TrieNode {
    struct TrieNode *children[SIZE];
    int isEnd;
};

// Create New Node
struct TrieNode* createNode() {
    struct TrieNode *node = (struct TrieNode*)malloc(sizeof(struct TrieNode));
    node->isEnd = 0;

    for(int i = 0; i < SIZE; i++)
        node->children[i] = NULL;

    return node;
}

// Insert Word
void insert(struct TrieNode *root, char word[]) {
    struct TrieNode *temp = root;

    for(int i = 0; word[i] != '\0'; i++) {
        int index = word[i] - 'a';

        if(temp->children[index] == NULL)
            temp->children[index] = createNode();

        temp = temp->children[index];
    }

    temp->isEnd = 1;
    printf("Word Inserted Successfully!\n");
}

// Search Word
int search(struct TrieNode *root, char word[]) {
    struct TrieNode *temp = root;

    for(int i = 0; word[i] != '\0'; i++) {
        int index = word[i] - 'a';

        if(temp->children[index] == NULL)
            return 0;

        temp = temp->children[index];
    }

    return temp->isEnd;
}

// Search Prefix
int searchPrefix(struct TrieNode *root, char prefix[]) {
    struct TrieNode *temp = root;

    for(int i = 0; prefix[i] != '\0'; i++) {
        int index = prefix[i] - 'a';

        if(temp->children[index] == NULL)
            return 0;

        temp = temp->children[index];
    }

    return 1;
}

// Main
int main() {
    struct TrieNode *root = createNode();
    int choice;
    char word[50];

    while(1) {
        printf("\n1.Insert Word");
        printf("\n2.Search Word");
        printf("\n3.Search Prefix");
        printf("\n4.Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter word: ");
                scanf("%s", word);
                insert(root, word);
                break;

            case 2:
                printf("Enter word to search: ");
                scanf("%s", word);

                if(search(root, word))
                    printf("Word Found!\n");
                else
                    printf("Word Not Found!\n");
                break;

            case 3:
                printf("Enter prefix to search: ");
                scanf("%s", word);

                if(searchPrefix(root, word))
                    printf("Prefix Found!\n");
                else
                    printf("Prefix Not Found!\n");
                break;

            case 4:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}