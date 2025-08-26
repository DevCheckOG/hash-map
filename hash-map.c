#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 10

struct Node {
    char* key;
    int value;
    struct Node* next;
};

struct HashMap {
    struct Node* table[TABLE_SIZE];
};

unsigned int hash(const char* key) {
    unsigned int hash = 0;

    while (*key) {
        hash = (hash * 31) + *key;
        key++;
    }

    return hash % TABLE_SIZE;
}


struct Node* createNode(const char* key, int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));

    newNode->key = strdup(key);
    newNode->value = value;
    newNode->next = NULL;

    return newNode;
}

void initHashMap(struct HashMap* map) {
    for (int i = 0; i < TABLE_SIZE; i++) map->table[i] = NULL;

}

void insert(struct HashMap* map, const char* key, int value) {
    unsigned int index = hash(key);
    struct Node* newNode = createNode(key, value);

    if (map->table[index] == NULL) {
        map->table[index] = newNode;
    } else {
        struct Node* temp = map->table[index];

        while (temp->next != NULL) {
            if (strcmp(temp->key, key) == 0) {
                temp->value = value;
                free(newNode->key);
                free(newNode);
                return;
            }

            temp = temp->next;
        }

        if (strcmp(temp->key, key) == 0) {
            temp->value = value;
            free(newNode->key);
            free(newNode);
        } else {
            temp->next = newNode;
        }
    }
}

int get(struct HashMap* map, const char* key) {
    unsigned int index = hash(key);
    struct Node* temp = map->table[index];

    while (temp != NULL) {
        if (strcmp(temp->key, key) == 0) return temp->value;
        temp = temp->next;
    }

    return -1;
}

void freeHashMap(struct HashMap* map) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        struct Node* temp = map->table[i];
        while (temp != NULL) {
            struct Node* toFree = temp;
            temp = temp->next;
            free(toFree->key);
            free(toFree);
        }
    }
}

const int main(void) {
    struct HashMap map;
    
    initHashMap(&map);
    insert(&map, "apple", 5);
    insert(&map, "banana", 8);
    insert(&map, "apple", 10);
    printf("Value for apple: %d\n", get(&map, "apple"));
    printf("Value for banana: %d\n", get(&map, "banana"));
    printf("Value for orange: %d\n", get(&map, "orange"));
    
    freeHashMap(&map);
  
    return 0;
}
