#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"

/* countLetters  (provided - do not modify)
 * Reads fp from the beginning and counts occurrences of each ASCII character.
 * Returns a heap-allocated array of size ASCII_SIZE, or NULL if malloc fails. */
long *countLetters(FILE *fp)
{
   long *asciiCount = (long *)malloc(sizeof(long) * ASCII_SIZE);
   if (asciiCount == NULL) {
      return NULL;
   }
   int ch;
   for (ch = 0; ch < ASCII_SIZE; ch++) {
      asciiCount[ch] = 0;
   }
   fseek(fp, 0, SEEK_SET);
   while ((ch = fgetc(fp)) != EOF) {
      asciiCount[ch] += 1;
   }
   return asciiCount;
}

/* argv[1]: input file to compress
   argv[2]: output - sorted character frequency list
   argv[3]: output - Huffman code table
   argv[4]: output - binary header (packed pre-order tree) */
int main(int argc, char **argv)
{
   /* Step 1: If argc != 5, print an error message and return EXIT_FAILURE. */


   /* Step 2: Open argv[1] with fopen mode "r". If NULL, print an error to stderr and return EXIT_FAILURE. */


   /* Step 3: Call countLetters(inFile) and store the result in asciiCount, then fclose inFile.
              If countLetters returns NULL, print an error and return EXIT_FAILURE. */


   /* Step 4: Build the sorted linked list.
              Allocate a dummy head ListNode with ptr = NULL and next = NULL.
              Loop i from 0 to ASCII_SIZE - 1; skip any i where asciiCount[i] == 0.
              For each remaining i, call initNode(i, asciiCount[i]) then addListNode(&list_head, tr).
              Always reassign list_head to the return value of addListNode. */


   /* Step 5: Open argv[2] with mode "w", call printList(list_head, sortfptr), then fclose. */


   /* Step 6: Call buildHuffmanTree(list_head) and store the root. list_head is invalid after this call. */


   /* Step 7: Open argv[3] with mode "w".
              Allocate a 256-byte char buffer, set buf[0] = '\0', and call huffmanPrint(root, treefptr, buf).
              free the buffer and fclose the file. */


   /* Step 8: Allocate a 1024-byte char buffer, set pre[0] = '\0', and call createPre(root, pre).
              Open argv[4] with mode "wb", call writefile(headerfp, pre), then free the buffer and fclose. */


   /* Step 9: Call freeHuffmanTree(root), then free(asciiCount). Valgrind must report zero leaks. */


   return EXIT_SUCCESS;
}
