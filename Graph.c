/***
* Michelle Schemkes 
* mschemke 
* 2024 Fall CSE101 PA2
* Graph.c
* Defines graph functions
***/
#include <stdio.h>
#include <stdlib.h>
#include "Graph.h"
#include "List.h"

// GraphObj structure definition
typedef struct GraphObj {
    List* adj;       
    int* color;      // Color array for BFS (0 = white, 1 = gray, 2 = black)
    int* parent;     
    int* distance;   
    int order;       
    int size;        
    int source;      
} GraphObj;

// Constructors-Destructors
Graph newGraph(int n) {
    Graph G = malloc(sizeof(GraphObj));
    G->adj = calloc(n + 1, sizeof(List));  // Array of adjacency lists
    G->color = calloc(n + 1, sizeof(int)); // Color array
    G->parent = calloc(n + 1, sizeof(int)); // Parent array
    G->distance = calloc(n + 1, sizeof(int)); // Distance array
    G->order = n;
    G->size = 0;
    G->source = NIL;

    for (int i = 1; i <= n; i++) {
        G->adj[i] = newList(); // Initialize adjacency list for each vertex
        G->color[i] = 0;  // Set all vertices to unvisited
        G->parent[i] = NIL;
        G->distance[i] = INF;
    }
    return G;
}

void freeGraph(Graph* pG) {
    if (pG != NULL && *pG != NULL) {
        for (int i = 1; i <= (*pG)->order; i++) {
            freeList(&(*pG)->adj[i]); // Free each adjacency list
        }
        free((*pG)->adj);
        free((*pG)->color);
        free((*pG)->parent);
        free((*pG)->distance);
        free(*pG);
        *pG = NULL;
    }
}

// Access functions
int getOrder(Graph G) {
    return G->order;
}

int getSize(Graph G) {
    return G->size;
}

int getSource(Graph G) {
    return G->source;
}

int getParent(Graph G, int u) {
    if (u < 1 || u > G->order) {
        return NIL;
    }
    return G->parent[u];
}

int getDist(Graph G, int u) {
    if (u < 1 || u > G->order) {
        return INF;
    }
    return G->distance[u];
}

void getPath(List L, Graph G, int u) {
    if (getSource(G) == NIL) {
        append(L, NIL);
    } else if (u == getSource(G)) {
        append(L, u);
    } else if (getParent(G, u) == NIL) {
        append(L, NIL);
    } else {
        getPath(L, G, getParent(G, u));
        append(L, u);
    }
}

// Manipulation procedures
void makeNull(Graph G) {
    for (int i = 1; i <= G->order; i++) {
        clear(G->adj[i]); // Clear each adjacency list
    }
    G->size = 0;
}

void addEdge(Graph G, int u, int v) {
    addArc(G, u, v);
    addArc(G, v, u);
    G->size--;
}

void addArc(Graph G, int u, int v) {
    moveFront(G->adj[u]);
    while (index(G->adj[u]) != -1 && get(G->adj[u]) < v) {
        moveNext(G->adj[u]);
    }
    if (index(G->adj[u]) == -1) {
        append(G->adj[u], v);
    } else {
        insertBefore(G->adj[u], v);
    }
    G->size++;
}

void BFS(Graph G, int s) {
    // initialize the graph
    for (int i = 1; i <= G->order; i++) {
        // initalize all vertices to 'white' (unvisited)
        G->color[i] = 0;
        G->distance[i] = INF;
        G->parent[i] = NIL;
    }

    // set the source vertex to search from
    G->source = s;
    G->color[s] = 1;
    G->distance[s] = 0;
    G->parent[s] = NIL;

    // create queue
    List Q = newList();
    append(Q, s);

    while (length(Q) != 0) {
        int curNode = front(Q);
        deleteFront(Q);

        // explore curNode's neighbors within its adjacency list
        moveFront(G->adj[curNode]);
        while (index(G->adj[curNode]) != -1) {
            int neighbor = get(G->adj[curNode]);

            // if neighbor is unvisited (white / 0), discover it
            if (G->color[neighbor] == 0) {
                G->color[neighbor] = 1; // gray
                G->distance[neighbor] = G->distance[curNode] + 1;
                G->parent[neighbor] = curNode;
                append(Q, neighbor);
            }
            moveNext(G->adj[curNode]);
        }

        G->color[curNode] = 2; // black
    }

    freeList(&Q);
}

// Other operations
void printGraph(FILE* out, Graph G) {
    for (int i = 1; i <= G->order; i++) {
        fprintf(out, "%d: ", i);
        moveFront(G->adj[i]);
        while (index(G->adj[i]) != -1) {
            fprintf(out, "%d ", get(G->adj[i]));
            moveNext(G->adj[i]);
        }
        fprintf(out, "\n");
    }
}


