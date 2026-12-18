# If the build fails

**Exact build command (run in `/tmp/demo_check/samiproject`):**

```sh
g++ -std=c++17 -I. console/main_console.cpp core/routing/RoutingEngine.cpp core/routing/Graph.cpp -o /tmp/demo_check/console_app
```

**First 15 lines of compiler output:**

```text
console/main_console.cpp:17:10: fatal error: '../core/search/trie.h' file not found
   17 | #include "../core/search/trie.h"
      |          ^~~~~~~~~~~~~~~~~~~~~~~
1 error generated.
```

**Undefined or mismatched identifiers**

| identifier | where it is used | where it is expected to be defined | does the definition exist anywhere? |
|---|---|---|---|
| `../core/search/trie.h` | `console/main_console.cpp:17` | `core/search/trie.h` | No. |
| `TrieMatch` | `console/main_console.cpp:664` | The missing trie header | No definition found in the project files. |
| `PrefixSearchService::searchStops` | `console/main_console.cpp:666` | The missing trie header | No definition found in the project files. |
| `PrefixSearchService::searchStudents` | `console/main_console.cpp:667` | The missing trie header | No definition found in the project files. |
| `PrefixSearchService::searchUsers` | `console/main_console.cpp:668` | The missing trie header | No definition found in the project files. |

**Best explanation:** The files in this working folder are from mismatched or incomplete project versions: the console still includes and calls the removed/missing trie implementation. Also, `CMakeLists.txt` requires a network fetch of Raylib and defines UI targets whose source files are absent. CMake configuration failed because the required Raylib clone could not be downloaded in this environment. The direct C++17 console build then failed on the missing trie header. No source files were changed to work around these issues.
