# trie.h

An stb-style, single header, case sensitive, trie implementation in C.

Usage:
```C
#include "trie.h"

...

trie* t = trie_make();

trie_insert(t, "apple", sizeof("apple"));

trie_search(t, "apple", sizeof("apple"));  // 1
trie_search(t, "app", sizeof("app"));      // 0
trie_starts_with(t, "app", sizeof("app")); // 1

trie_insert(t, "app", sizeof("app"));
trie_search(t, "app", sizeof("app"));      // 1

trie_free(t);
```

Compile the example with: `gcc example.c -Wall -Wextra`
