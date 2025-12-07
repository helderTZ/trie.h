#ifndef TRIE_H_
#define TRIE_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <limits.h>

#define LETTERS 26*2+10

/**
 * [______________________________________________________________]
 *  0        9A                        Za                        z
 */
#define NUMBER_TO_INDEX(c) ((c) - 48)
#define UPPER_TO_INDEX(c) (((c) - 'A') + 10)
#define LOWER_TO_INDEX(c) (((c) - 'a') + 10 + 26)

#define IS_UPPER(c) (((c) >= 'A') && ((c) <= 'Z'))
#define IS_LOWER(c) (((c) >= 'a') && ((c) <= 'z'))
#define IS_NUMBER(c) (((c) >= '0') && ((c) <= '9'))
#define IS_VALID(c) (IS_NUMBER(c) || IS_UPPER(c) || IS_LOWER(c))

#define GET_INDEX(c)                        \
        IS_NUMBER(c) ? NUMBER_TO_INDEX(c) : \
        IS_UPPER(c)  ? UPPER_TO_INDEX(c)  : \
        IS_LOWER(c)  ? LOWER_TO_INDEX(c)  : -1

typedef struct trie_node_t {
    struct trie_node_t* children[LETTERS];
    bool leaf;
} trie_node;

typedef struct trie_t {
    trie_node* root;
} trie;

trie* trie_make();
void trie_insert(trie* t, char* word, int len);
bool trie_search(trie* t, char* word, int len);
bool trie_starts_with(trie* t, char* prefix, int len);
void trie_free(trie* t);

#ifdef TRIE_IMPLEMENTATION

trie* trie_make() {
    trie* t = (trie*)malloc(sizeof(trie));
    t->root = (trie_node*)calloc(1, sizeof(trie_node));
    return t;
}

void trie_insert(trie* t, char* word, int len) {
    trie_node* node = t->root;
    int i = 0;
    for (; i < len-1; i++) {
        if (!IS_VALID(word[i])) continue;
        int letter = GET_INDEX(word[i]);
        if (node && node->children[letter] == NULL) break;
        if (i == len-2) node->leaf = true;
        node = node->children[letter];
    }
    for (; i < len-1; i++) {
        if (!IS_VALID(word[i])) continue;
        int letter = GET_INDEX(word[i]);
        node->children[letter] = (trie_node*)calloc(1, sizeof(trie_node));
        if (i == len-2) node->leaf = true;
        node = node->children[letter];
    }
}

bool trie_search(trie* t, char* word, int len) {
    trie_node* node = t->root;
    if (!node) return false;

    bool reached_leaf = false;
    for (int i = 0; i < len-1; i++) {
        if (!IS_VALID(word[i])) return false;
        int letter = GET_INDEX(word[i]);
        if (node->children[letter]) {
            reached_leaf = node->leaf;
            node = node->children[letter];
        } else {
            return false;
        }
    }

    return reached_leaf;
}

bool trie_starts_with(trie* t, char* prefix, int len) {
    trie_node* node = t->root;
    if (!node) return false;

    for (int i = 0; i < len-1; i++) {
        if (!IS_VALID(prefix[i])) return false;
        int letter = GET_INDEX(prefix[i]);
        if (node->children[letter]) {
            node = node->children[letter];
        } else {
            return false;
        }
    }

    return true;
}

void free_node(trie_node* node) {
    for (int i = 0; i < LETTERS; i++) {
        if (node->children[i] != NULL) {
            free_node(node->children[i]);
            node->children[i] = NULL;
        }
    }
    if (node != NULL) free(node);
}

void trie_free(trie* t) {
    free_node(t->root);
    free(t);
}

#endif  // TRIE_IMPLEMENTATION

#endif  // TRIE_H_
