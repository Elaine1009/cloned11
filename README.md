[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/g90C1IeT)
# HW11: Huffman Coding

```
              +-------+
              |       |
              |  13   |
              +-------+
             /         \
        0   /             \   1
     +-----+               +-----+
     |  6  |               |  7  |
     +-----+               +-----+
      /   \                 /   \
   0 /     \ 1           0 /     \ 1
+-----+  +-----+       +-----+  +-----+
| 'g' |  |  3  |       |  3  |  |  4  |
|  3  |  +-----+       +-----+  +-----+
+-----+   /   \         /   \    /   \
       0 /     \ 1   0 /     \ 1 ...
     +---+   +---+ +---+   +---+
     |'s'|   |' '| |'o'|   | ? |
     | 1 |   | 2 | | 3 |   |...|
     +---+   +---+ +---+   +---+
```

## Goals

In this assignment you will implement a widely-used file compression algorithm
called **Huffman Encoding**, invented by David A. Huffman in 1952.  You will work with:

- **Binary trees** - to represent the encoding tree
- **Sorted linked lists** - to build the tree bottom-up by frequency
- **Bitwise operations** - to pack tree metadata into a compact binary header

---

## Background

### 1. Why Not Just Use ASCII?

Every ASCII character is stored in 8 bits, regardless of how often it appears
in a file.  For a 13-character string like `"go go gophers"` that is 104 bits.
But the string only contains 8 distinct characters, so 3 bits per character
would suffice - only 39 bits total.

Huffman goes one step further: assign *shorter* codes to *more frequent*
characters and *longer* codes to rare ones.  The result is often a significant
reduction in total bits.

### 2. Building the Huffman Tree

1. **Count** how many times each character appears in the input.
2. Create one leaf `TreeNode` per character that appears (count > 0).
3. Insert all leaf nodes into a **sorted linked list**, ordered by count
   (ascending).  Break ties by ASCII value (lower value to earlier in list).
4. Repeat until only one node remains in the list:
   - Remove the two front nodes (lowest counts).
   - Create a new internal `TreeNode` whose count is their sum.
   - Re-insert the new node into the list in sorted order.
5. The remaining single node is the root of the Huffman tree.

### 3. Deriving the Codes

Traverse the tree from root to each leaf.  Every left branch adds a `'0'` to
the code; every right branch adds a `'1'`.  A leaf's accumulated string is its
Huffman code.

Example for `"go go gophers"` (counts: g=3, o=3, space=2, p=1, h=1, e=1, r=1, s=1):

| Character | Code   |
|-----------|--------|
| `' '`     | `101`  |
| `'e'`     | `1100` |
| `'g'`     | `00`   |
| `'h'`     | `1101` |
| `'o'`     | `01`   |
| `'p'`     | `1110` |
| `'r'`     | `1111` |
| `'s'`     | `100`  |

### 4. The Binary Header

To decompress a file, the decoder must reconstruct the same Huffman tree.
We store the tree at the start of the compressed file using a **pre-order traversal**:

- For each **internal node**: write one `0`-bit.
- For each **leaf node**: write one `1`-bit, then the 8-bit ASCII value of the character.
- After the full traversal, write one final `0`-bit to mark the end of the tree.

Because a file is written byte-by-byte, you must accumulate bits in a buffer and
flush it whenever it fills to 8 bits.  The final partial byte is right-padded with
`0` bits.

---

## What You Need To Do

You are given skeleton code in `huffman.c` and `hw11.c`.  Every function
body is empty.  Detailed step-by-step instructions are provided in the
comments directly above each function.

### Files and Their Roles

| File | Your Job |
|------|----------|
| `huffman.h` | Provided. Contains struct definitions and all function prototypes. Do not modify. |
| `huffman.c` | **Implement all functions** listed below. |
| `hw11.c` | `countLetters` is provided. **Fill in `main`** by following the numbered steps in the comments. |
| `Makefile` | Provided. Use as-is. |

### Functions to Implement in `huffman.c`

#### Tree Node Operations

**`initNode(int label, long count)`**  
Allocate and initialize a leaf `TreeNode`.  Sets `left` and `right` to NULL.

**`buildTreeNode(int label, TreeNode *left, TreeNode *right)`**  
Allocate an internal `TreeNode` whose count is the sum of its children's counts.

**`freeHuffmanTree(TreeNode *ptr)`**  
Recursively free all nodes in the tree using post-order traversal.

**`huffmanPrint(const TreeNode *ptr, FILE *fp, char *str)`**  
Recursively traverse the tree and print each character's Huffman code to `fp`.  
Format: `<char>:<bitstring>\n`  
Build the bit-string by appending `'0'` (left) or `'1'` (right) to `str`,
then restoring `str` to its original length before returning.

#### Linked List Operations

**`treeNodeCompare(TreeNode *tp1, TreeNode *tp2)`**  
Return `1` if `tp1` should be ordered after `tp2`; `0` otherwise.  
Primary key: count (ascending). Tiebreak: ASCII label (ascending).

**`addListNode(ListNode **list, TreeNode *new_object)`**  
Insert a new `ListNode` into the sorted list.  Update `*list` if the new
node becomes the head.  Return the head of the list.

**`removeListNode(ListNode **list)`**  
Remove and return the front `ListNode`.  Advance `*list` to the next node.

**`printList(const ListNode *list, FILE *fp)`**  
Print `<char>:<count>\n` for every node in the list.

#### Header / Bit-Packing

**`createPre(TreeNode *tree, char *pre)`**  
Build the pre-order header string by appending to `pre`:
`'0'` for internal nodes; `'1'` + raw character byte for leaves.

**`writefile(FILE *fp, char *pre)`**  
Pack the header string into a binary bitstream and write it to `fp`.
Use a bit-buffer; flush every 8 bits. Right-pad the final byte with `0`s.

### Filling in `main` (`hw11.c`)

`main` has **9 numbered steps** in its comments.  Follow them in order:

1. Validate argument count.
2. Open and validate the input file.
3. Call `countLetters`, then close the input file.
4. Build the sorted linked list from the frequency array.
5. Write the sorted list to `argv[2]`.
6. Build the Huffman tree from the list.
7. Write the Huffman code table to `argv[3]`.
8. Build and write the binary header to `argv[4]`.
9. Free all heap memory (`freeHuffmanTree` + `free(asciiCount)`).

---

## Program Usage

```
./hw11 <inputFile> <sortedFile> <huffmanFile> <headerFile>
```

Example:

```
./hw11 testcases/gophers gophers_sorted gophers_huffman gophers_header
```

---

## Testing Your Code

Five test cases are provided.  Use `make` targets to run them:

```bash
make test1        # testcases/basic
make test2        # testcases/gophers
make test3        # testcases/para
make test4        # testcases/prideandprejudice
make test5        # testcases/woods
make testall      # run all five
```

Each test uses `diff -w` to compare your output against the reference files in
`expected/`.  No output from `diff` means the test passed.

For the binary header files, use `xxd` to inspect byte content:

```bash
xxd header2
xxd expected/gophers_header
```

### Memory Check

```bash
make memory
```

Valgrind log files `log1`-`log5` are written to the working directory.
**You lose 1 point per byte leaked; 100 or more bytes leaked results in a zero.**

---

## Useful C Reminders

- `malloc` returns `NULL` on failure - always check.
- `strlen` does not count the null terminator; account for it when sizing buffers.
- Bitwise operators: `<<` (left shift), `>>` (right shift), `|` (OR), `&` (AND).
- `fwrite(&byte, 1, 1, fp)` writes exactly one byte to a binary file.
- Open header files with `"wb"` (write binary) so no newline translation occurs.

---

## Submission

Submit only:

1. `hw11.c`
2. `huffman.c`

