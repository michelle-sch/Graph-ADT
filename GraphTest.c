/***
* Michelle Schemkes 
* mschemke 
* 2024 Fall CSE101 PA2
* GraphTest.c
* Tests graph functions
***/
#include <stdio.h>
#include <stdlib.h>
#include "Graph.h"
#include "List.h"

int main() {
    // Create a new Graph with 6 vertices
    Graph G = newGraph(6);

    // Test getOrder and getSize
    printf("Graph Order: %d (Expected: 6)\n", getOrder(G));
    printf("Graph Size: %d (Expected: 0)\n", getSize(G));

    addEdge(G, 1, 2);
    addEdge(G, 1, 3);
    addEdge(G, 2, 4);
    addEdge(G, 2, 5);
    addEdge(G, 3, 4);
    addEdge(G, 5, 6);

    // Test getSize after adding edges
    printf("Graph Size after adding edges: %d (Expected: 6)\n", getSize(G));

    // Print the graph to verify adjacency list structure
    printf("\nAdjacency list representation of G:\n");
    printGraph(stdout, G);

    // Perform BFS starting from vertex 1
    BFS(G, 1);
    printf("\nBFS from vertex 1:\n");

    // Test getDist, getParent, and getPath for various vertices
    for (int i = 1; i <= 6; i++) {
        printf("Distance from 1 to %d: %d\n", i, getDist(G, i));
        printf("Parent of %d: %d\n", i, getParent(G, i));
    }

    // Test getPath
    List L = newList();
    printf("\nShortest path from 1 to 6: ");
    getPath(L, G, 6);
    if (front(L) == NIL) {
        printf("No path exists\n");
    } else {
        printList(stdout, L);
        printf("\n");
    }

    // Clean up the list
    freeList(&L);

    // Perform BFS starting from vertex 2
    BFS(G, 2);
    printf("\nBFS from vertex 2:\n");

    // Test getDist, getParent, and getPath again
    L = newList();
    getPath(L, G, 6);
    printf("Shortest path from 2 to 6: ");
    printList(stdout, L);
    printf("\n");

    freeList(&L);

    // Test adding an arc (directed edge)
    addArc(G, 6, 4);
    printf("\nAfter adding an arc from 6 to 4:\n");
    printGraph(stdout, G);

    // Clean up
    freeGraph(&G);
    printf("\nGraph has been freed.\n");

    return 0;
}