#include <stdio.h>
#include <getopt.h>
#include <stdlib.h>
#include <string.h>

unsigned int codeArray[256];
unsigned int* codes[256];
int debug;
int length[256];

// Print the occurrences of each character in a text
         // go through the array
         // if the occurences of that char is > 0
        // print LF and its freq or print space and its freq or print other chars and their freq
        // close the file once done
int printFreq(FILE *rd,  int arr[])
{
                 for(int i = 0; i <256; i++)
                 {
                        if (arr[i] > 0) {
                                if (i == 10) {
                                        printf("LF %d\n", arr[i]);
                                             }
                                if (i == 32) {
                                        printf("SPACE  %d\n", arr[i]);
                                             }
                                if(i != 32 && i != 10) {
                                         printf("%c  %d\n",(char) i, arr[i]);
                                                       }
                                         }
                  }   fclose(rd);
 }

typedef struct Huff {
        char data;
        unsigned freq;
        struct Huff* left;
        struct Huff* right;
} Huff;


// CREATE A NEW NODE
        // 1. Allocate memory for the new node
        //2. Node must have a value stored
        // 3. Point to the left child of the new node
        //4. Point to the right child of the new node
Huff* createNode(char data, unsigned freq) {
        Huff* node = (Huff*)malloc(sizeof(Huff));
        node->data = data;
        node->freq = freq;
        node->left = NULL;
        node->right = NULL;
        return node;                                            }

// sort the forest of nodes in ascending order node1->freq < node2->freq < node3->freq < ....
       // use a Huff* array because we need to access the elements in the array (which are nodes)
       //  and need to compare their freqs
void  sortForestNodes(Huff* forest[],int  size)
{
       for (int i = 0; i < size - 1; i++) {
               for(int j = 0; j < size - i - 1; j++) {
                       if(forest[j]->freq >  forest[j+1]->freq) {
                               Huff* node = forest[j];
                               forest[j] = forest[j+1];
                               forest[j+1] = node;                    }
                                                                             }
                                          }
}
// Create a forest of tree nodes for characters that have a count above 0
                       // Traverse through every char that has a frequency above 0
                       // Create a node for each character read in the text
                       // (char)i casts the integer to an ASCII VALUE
                       //freq[I] is the frequency of that char
                       // Increase the size of forest for each node-tree added

//Sort the forest of nodes
// while there are more than 1 node in the forest
// Since sorted from least to greatest, then the first two are the least frequencies
// set the combined node to have data of '#' and its freq = left child->freq + right child->freq
// the parent has its children be the left kid and right kid
//Update the old node; make the initial node of forest = to parent ; forest[0] = parent
// Update the list of nodes, move elements up starting from second element of forest
// Move elements at the k+1th position to kth position
// Decrease the forest size
//Resort the nodes since parent node may have frequency >= other nodes->freq
Huff*  buildTree( int freq[])
{

                Huff* forest[256];
                int forestSize = 0;

                for (int k = 0; k < 256; k++) {
                        if (freq[k] > 0) {
                                forest[forestSize] = createNode((char)k,freq[k]);
                                forestSize++;  }
                                             }

                sortForestNodes(forest, forestSize);

                while( forestSize > 1) {
                        Huff* leftKid = forest[1];
                        Huff* rightKid = forest[0];
                        Huff* parent = createNode("#", leftKid->freq + rightKid->freq);
                        parent->left = leftKid;
                        parent->right = rightKid;

                        forest[0] = parent;
                        for(int k = 1; k < forestSize - 1; k++) {
                                forest[k] = forest[k+1];
                                                                }
                        forestSize--;
                        sortForestNodes(forest, forestSize);
                                       }
                return forest[0];
  }

  // print the size of the root
  int prinSize(Huff* node) {
          printf ("combined is right + left to %d\n", node->freq);
                           }
  // check if reached a leaf node
  int ifLeafNode(Huff * root) {
          return (root->left == NULL) && (root->right == NULL);
                              }
   int  pArr(int arr[], int n)
  {
      int i;
      for (i = 0; i < n; ++i)
          printf("%d", arr[i]);

      printf("\n");
  }

  // Traverse the huffman tree
  // if the left and the right of the node  are none, then it is a leaf node
  // pack the bit sequence into a codes[]
  // pack the length of the code into lenght[]
  // If debug, then represent char as LINE-FEED, SPACE, or other char and print its code
  // // It's not a leaf node, so traverse to find the leaf
  //so go left with bit '0'(add to bit sequence)
  // and Go right with bit '1' (add to bit sequence)
  void traverse(Huff* root,int bitPath[], int depth)
   {
          if(ifLeafNode(root))
          {
                  int* bitcode =(int*)malloc(depth*sizeof(int));
                  for (int i = 0; i < depth; i++) {
                  bitcode[i] = bitPath[i];
                                                  }
                  length[root->data] = depth;
                  codes[root->data] = bitcode;

                  if (debug)  {
                          if (root->data == 10) {
                                     printf("LF ");
                                     pArr(bitPath, depth);
                                                 }
                          if (root->data == 32) {
                                     printf("SPACE");
                                     pArr(bitcode, depth);
                                                }
                          if(root->data != 32 && root->data != 10) {
                                  printf("%c%d", root->data, depth);
                                  pArr(bitcode, depth);              }
                               }
          }
          if (root->left) {
                  bitPath[depth] = 0;
                  traverse(root->left, bitPath, depth + 1);
                            }
          if (root->right) {
                  bitPath[depth] = 1;
                  traverse(root->right, bitPath,depth + 1);
                            }
   }

   int buffCount = 0; // how many bits have been read from buffer
   unsigned int buff = 0; // one byte buffer to hold the bits

   int main(int argc, char *argv[]) {

           int c;
           int arr[256] = { 0 }; // to store the freqs
           int bit[32];         // hold bit sequences

           // for the command line args
           char*  in =  "completeShakespeare.txt";
           char*  out  = "huff2.out";

           while ((c = getopt (argc,argv, "iod:")) != -1)
                   switch (c)
           {
                    case 'i':
                           in = optarg;
                           break;
                   case 'o':
                           out = optarg;
                           break;
                   case 'd':
                           debug = 1;
                           break;
                   default:
                           fprintf (stderr,"Unknown option character `\\x%x'.\n",optopt);

                   return 1;
            }

           // Assign text of completeshakespeare to 'read'
           FILE* fd_in = fopen("completeShakespeare.txt", "r");

           // to read each char in the open file
           // if reach end of file, then exit loop
           // else increment and continue
            while (c = fgetc(fd_in)) {
                   if (c == EOF) {
                           break; }
                   arr[c]++;
                                     }


           // if debug on then print the freqs of the array
           if (debug) {
                   printFreq(fd_in, arr);
                       }
           // assign Huff* structure to r (node), then get the root of the tree
           Huff *r;
           r = buildTree(arr);

           // if debug on then print the size of root
           if (debug) {
                   prinSize(r);
                       }

           // traverse the tree and obtain the codes for each char
           traverse(r, bit, 0);

           fd_in = fopen("completeShakespeare.txt", "r");
           FILE* fd_out = fopen("huff2.out", "wb");


           int t, len;
           unsigned int *b;
           unsigned int* s;
           buffCount = 0; // to keep track of bits in buffer

           // read each char in the in file
                  while ((t= fgetc(fd_in)) != EOF) {

                          len = length[t];
                          b = codes[t];
                          for (int i = 0; i < len; i++) {
                                  buff <<= 1;
                                  buff |= b[i];
                                  buffCount = buffCount + 1;
                                  if (buffCount == 8) {
                                          unsigned char byteC = buff;
                                          fwrite(&byteC, sizeof(byteC), 1, fd_out);
                                          buffCount = 0;
                                                      }
                                                           }
                                                   }
                  if (buffCount > 0) {
                          buff <<= (8 - buffCount);
                          unsigned char byteC = buff;
                          fwrite(&byteC, sizeof(byteC), 1, fd_out);
                                      }
                  fclose(fd_in);
                  fclose(fd_out);
                  return 0;

          }
