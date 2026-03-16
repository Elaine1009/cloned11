#ifndef HW11_H
#define HW11_H

#define ASCII_SIZE 256

/* -----------------------------------------------------------------------
 * Data Structures
 *
 * TreeNode  - a single node in the Huffman binary tree.
 *   label   : the ASCII character this leaf represents.
 *             Internal nodes (non-leaves) use label 0.
 *   count   : frequency of the character for a leaf, or the sum of the
 *             frequencies of all leaves below it for an internal node.
 *   left    : pointer to the left child  (left branch encodes bit 0)
 *   right   : pointer to the right child (right branch encodes bit 1)
 *
 * ListNode  - a node in the sorted linked list used to build the tree.
 *   ptr     : pointer to the root of a Huffman (sub)tree
 *   next    : pointer to the next ListNode in the list
 * ----------------------------------------------------------------------- */

typedef struct TreeNode {
   int label;
   long count;
   struct TreeNode *left;
   struct TreeNode *right;
} TreeNode;

typedef struct ListNode {
   TreeNode *ptr;
   struct ListNode *next;
} ListNode;

/* -----------------------------------------------------------------------
 * Function Prototypes - implement all of these in huffman.c
 * ----------------------------------------------------------------------- */

/* Allocate and initialize a new leaf TreeNode with the given label and
 * count. Left and right must be set to NULL. */
TreeNode *initNode(int label, long count);

/* Recursively free every TreeNode in the tree rooted at ptr.
 * Use post-order traversal so children are freed before the parent. */
void freeHuffmanTree(TreeNode *ptr);

/* Recursively traverse the tree and print the Huffman code for each
 * leaf character to fp. Format per line: <char>:<bitstring>
 * str is a caller-allocated buffer that holds the current path. */
void huffmanPrint(const TreeNode *ptr, FILE *fp, char *str);

/* Compare two TreeNodes for sorted-list ordering.
 * Return 1 if tp1 should come after tp2, 0 if it should come before.
 * Primary sort key: count ascending. Tiebreak: label ascending. */
int treeNodeCompare(TreeNode *tp1, TreeNode *tp2);

/* Build the final Huffman tree from the sorted linked list by repeatedly
 * merging the two lowest-count nodes until one root remains.
 * Returns the root TreeNode of the completed tree. */
TreeNode *buildHuffmanTree(ListNode *list);

/* Insert a new ListNode wrapping new_object into the sorted list *list.
 * Updates *list if the new node becomes the new head.
 * Returns the (possibly new) head of the list. */
ListNode *addListNode(ListNode **list, TreeNode *new_object);

/* Remove and return the front ListNode from *list.
 * Advances *list to the next node. The caller must free the returned
 * shell when done, but must NOT free the TreeNode it contains. */
ListNode *removeListNode(ListNode **list);

/* Print every node in the list to fp. Format per line: <char>:<count> */
void printList(const ListNode *list, FILE *fp);

/* Perform a pre-order traversal of the tree and build the header string
 * in pre. Internal nodes append '0'. Leaf nodes append '1' followed by
 * the raw character byte. pre is a caller-allocated buffer. */
void createPre(TreeNode *tree, char *pre);

/* Pack the header string pre into a binary bitstream and write it to fp.
 * '0' in pre contributes one 0-bit. '1' in pre contributes one 1-bit
 * followed by 8 bits of the next byte (the character). Bits accumulate
 * in a buffer flushed every 8 bits. The final partial byte is padded
 * with 0s on the right. */
void writefile(FILE *fp, char *pre);

#endif
