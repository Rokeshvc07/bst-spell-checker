# High-Performance BST Spell Checker

A high-performance spell-checking application that combines a C-based Binary Search Tree engine with a Python Flask backend for lightning-fast word validation.

The application efficiently handles dictionaries containing up to **4.5 million words** using dynamic heap allocation, Fisher–Yates randomization, and an optimized Binary Search Tree.

## Features

- High-speed spell checking
- Binary Search Tree implementation in C
- Fisher–Yates Shuffle for balanced insertion
- Dynamic heap memory allocation
- Flask backend integration
- Responsive web interface
- Efficient iterative BST search
- Handles dictionaries up to 4.5 million words

## Tech Stack

- C
- Python
- Flask
- HTML
- CSS
- JavaScript

## Algorithms Used

- Binary Search Tree (BST)
- Fisher–Yates Shuffle
- Iterative BST Traversal
- Dynamic Heap Memory Allocation

## Data Structures

- Binary Search Tree
- Dynamic Arrays
- Heap Memory Allocation
- Pointer Arrays

How It Works

User

↓

Flask Backend

↓

C Spell Checker Engine

↓

Load Dictionary

↓

Shuffle Dictionary (Fisher-Yates)

↓

Build Balanced BST

↓

Search Word

↓

Return Correct / Incorrect

## Performance

- Supports dictionaries containing up to 4.5 million words
- Balanced BST through Fisher–Yates randomization
- Logarithmic search complexity (O(log n))
- Iterative traversal to avoid recursion overhead
- Dynamic heap allocation for large datasets
## Future Improvements

- AVL Tree implementation
- Red-Black Tree implementation
- Trie-based spell checker
- Word suggestions
- Levenshtein Distance support
- Auto-complete
- Multi-language dictionaries
