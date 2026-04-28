#ifndef GRAPH_H
#define GRAPH_H

#define GRAPH_MAX_VERTICES 128

typedef struct AdjNode {
    int vertex;
    int weight;
    struct AdjNode *next;
} AdjNode;

typedef struct {
    AdjNode *adj[GRAPH_MAX_VERTICES];
    int num_vertices;
    int directed;
} Graph;

Graph *graph_create(int num_vertices, int directed);
void   graph_destroy(Graph *g);
void   graph_add_edge(Graph *g, int u, int v, int weight);
int    graph_has_edge(Graph *g, int u, int v);
void   graph_bfs(Graph *g, int start);
void   graph_dfs(Graph *g, int start);
void   graph_print(Graph *g);

#endif
