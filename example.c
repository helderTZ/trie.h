#define TRIE_IMPLEMENTATION
#include "trie.h"

#include <stdio.h>

// Taken from: https://stackoverflow.com/a/1961222
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"

void expect(int expected, int actual) {
    printf("Expected %d, got %d %s\n", expected, actual, expected == actual ? GREEN "OK" RESET : RED "NOK" RESET);
}

int main() {
    trie* t = trie_make();

    trie_insert(t, "apple", sizeof("apple"));
    expect(1, trie_search(t, "apple", sizeof("apple")));
    expect(0, trie_search(t, "app", sizeof("app")));
    expect(1, trie_starts_with(t, "app", sizeof("app")));

    trie_insert(t, "app", sizeof("app"));
    expect(1, trie_search(t, "app", sizeof("app")));

    trie_free(t);

    return 0;
}