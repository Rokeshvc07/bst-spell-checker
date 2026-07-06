/*
 * spellchecker.c  —  Heavy-Duty BST Spell Checker (Heap Memory Edition)
 * ═══════════════════════════════════════════════════════════════════════════
 * Upgraded to handle 4.5 Million words using dynamic Heap Allocation (malloc)
 * to prevent Windows Stack Overflow limits.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define DICTIONARY_PATH  "backend/dictionary.txt"
#define MAX_WORD_LEN     64
#define MAX_WORDS        4500000   /* UPGRADED: 4.5 Million ceiling */

typedef struct BSTNode {
    char            word[MAX_WORD_LEN];
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

static BSTNode *bst_insert(BSTNode *root, const char *word) {
    BSTNode *node = malloc(sizeof(BSTNode));
    if (!node) return root; 
    strncpy(node->word, word, MAX_WORD_LEN - 1);
    node->word[MAX_WORD_LEN - 1] = '\0';
    node->left = node->right = NULL;

    if (!root) return node;

    BSTNode *cur = root;
    for (;;) {
        int cmp = strcmp(word, cur->word);
        if (cmp < 0) {
            if (!cur->left)  { cur->left  = node; break; }
            cur = cur->left;
        } else if (cmp > 0) {
            if (!cur->right) { cur->right = node; break; }
            cur = cur->right;
        } else {
            free(node); 
            break;
        }
    }
    return root;
}

static int bst_search(const BSTNode *root, const char *word) {
    while (root) {
        int cmp = strcmp(word, root->word);
        if      (cmp < 0) root = root->left;
        else if (cmp > 0) root = root->right;
        else              return 1;
    }
    return 0;
}

static void fisher_yates_shuffle(char **arr, int n) {
    srand((unsigned)time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char *tmp = arr[i];
        arr[i]    = arr[j];
        arr[j]    = tmp;
    }
}

static void to_lower(char *s) {
    for (; *s; s++) *s = (char)tolower((unsigned char)*s);
}

static void trim_right(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len-1] == '\n' || s[len-1] == '\r' ||
                        s[len-1] == ' '  || s[len-1] == '\t')) {
        s[--len] = '\0';
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: spellchecker <word>\n");
        return 1;
    }

    char query[MAX_WORD_LEN];
    strncpy(query, argv[1], MAX_WORD_LEN - 1);
    query[MAX_WORD_LEN - 1] = '\0';
    to_lower(query);
    trim_right(query);

    if (query[0] == '\0') {
        puts("INCORRECT");
        return 0;
    }

    FILE *fp = fopen(DICTIONARY_PATH, "r");
    if (!fp) {
        fprintf(stderr, "Error: cannot open %s\n", DICTIONARY_PATH);
        return 1;
    }

    /* ── DYNAMIC HEAP ALLOCATION (Crucial for 4 Million words) ── */
    char **word_ptrs = malloc(MAX_WORDS * sizeof(char*));
    char *word_pool = malloc(MAX_WORDS * MAX_WORD_LEN);
    
    if (!word_ptrs || !word_pool) {
        fprintf(stderr, "Error: System ran out of RAM allocating 4M words.\n");
        fclose(fp);
        return 1;
    }

    int word_count = 0;
    char buf[MAX_WORD_LEN];
    
    while (word_count < MAX_WORDS && fscanf(fp, "%63s", buf) == 1) {
        to_lower(buf);
        char *current_word_loc = word_pool + (word_count * MAX_WORD_LEN);
        strncpy(current_word_loc, buf, MAX_WORD_LEN - 1);
        current_word_loc[MAX_WORD_LEN - 1] = '\0';
        word_ptrs[word_count] = current_word_loc;
        word_count++;
    }
    fclose(fp);

    fisher_yates_shuffle(word_ptrs, word_count);

    BSTNode *root = NULL;
    for (int i = 0; i < word_count; i++) {
        root = bst_insert(root, word_ptrs[i]);
    }

    puts(bst_search(root, query) ? "CORRECT" : "INCORRECT");

    /* Free the massive memory blocks before exiting */
    free(word_ptrs);
    free(word_pool);

    return 0;
}