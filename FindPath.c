/***
* Michelle Schemkes 
* mschemke 
* 2024 Fall CSE101 PA2 
* FindPath.c
* Main program which finds shortest path on a graph between points
***/
#include <stdio.h>
#include <stdlib.h>
#include "Graph.h"
#include "List.h"

int main(int argc, char* argv[]) {
    // check that exactly 3 input arguments are given
    if (argc != 3) {
        printf("Usage: %s <input file> <output file>\n", argv[0]);
        exit(1);
    }

    // open up the input file with 'r' permissions
    FILE* in = fopen(argv[1], "r");
    if (in == NULL) {
        printf("Error: unable to open file %s for reading\n", argv[1]);
        exit(1);
    }

    // open up the output file with 'w' permissions
    FILE* out = fopen(argv[2], "w");
    if (out == NULL) {
        printf("Error: unable to open file %s for writing\n", argv[2]);
        exit(1);
    }

    // capture the first line of the input file and store as 'n'
    int n;
    fscanf(in, "%d", &n);

    // create a newGraph
    Graph G = newGraph(n);

    // capture two numbers at a time and addEdge with those two edges (in a while loop until num1 and num2 both == 0)
    int num1, num2;
    while (fscanf(in, "%d %d", &num1, &num2) != EOF && (num1 != 0 || num2 != 0)) {
        addEdge(G, num1, num2);
    }

    // print the graph to the output file
    printGraph(out, G);

    // start of the second part of the input file
    // read in each pair of vertices and find the shortest path
    while (fscanf(in, "%d %d", &num1, &num2) != EOF && (num1 != 0 || num2 != 0)) {
        // Perform BFS from source vertex num1
        BFS(G, num1);

        // Check if a path exists (if getDist returns INF, no path exists)
        if (getDist(G, num2) != INF) {
            List L = newList();
            getPath(L, G, num2); // Retrieve the shortest path to num2

            // Print the distance and the path
            fprintf(out, "\nThe distance from %d to %d is %d\n", num1, num2, getDist(G, num2));
            fprintf(out, "A shortest %d-%d path is: ", num1, num2);
            printList(out, L);
            fprintf(out, "\n");

            freeList(&L);
        } else {
            // No path exists
            fprintf(out, "\nThe distance from %d to %d is infinity\n", num1, num2);
            fprintf(out, "No %d-%d path exists\n", num1, num2);
        }
    }

    // Free the graph, close input and output files, and return 0
    freeGraph(&G);
    fclose(in);
    fclose(out);
    
    return 0;
}

