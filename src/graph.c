#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"
#include "queue.h"

Graph *graph_create(int num_vertices, int directed) {
    Graph *g = calloc(1, sizeof(Graph));
    g->num_vertices = num_vertices;
    g->directed = directed;
    return g;
}

void graph_destroy(Graph *g) {
    for (int i = 0; i < g->num_vertices; i++) {
        AdjNode *cur = g->adj[i];
        while (cur) {
            AdjNode *next = cur->next;
            free(cur);
            cur = next;
        }
    }
    free(g);
}

static void add_directed_edge(Graph *g, int u, int v, int weight) {
    AdjNode *node = malloc(sizeof(AdjNode));
    node->vertex = v;
    node->weight = weight;
    node->next   = g->adj[u];
    g->adj[u]    = node;
}

void graph_add_edge(Graph *g, int u, int v, int weight) {
    add_directed_edge(g, u, v, weight);
    if (!g->directed) add_directed_edge(g, v, u, weight);
}

int graph_has_edge(Graph *g, int u, int v) {
    AdjNode *cur = g->adj[u];
    while (cur) {
        if (cur->vertex == v) return 1;
        cur = cur->next;
    }
    return 0;
}

void graph_bfs(Graph *g, int start) {
    int visited[GRAPH_MAX_VERTICES] = {0};
    Queue *q = queue_create();

    visited[start] = 1;
    queue_enqueue(q, start);

    printf("BFS from %d: ", start);
    while (!queue_is_empty(q)) {
        int v = queue_dequeue(q);
        printf("%d ", v);

        AdjNode *cur = g->adj[v];
        while (cur) {
            if (!visited[cur->vertex]) {
                visited[cur->vertex] = 1;
                queue_enqueue(q, cur->vertex);
            }
            cur = cur->next;
        }
    }
    printf("\n");
    queue_destroy(q);
}

static void dfs_visit(Graph *g, int v, int *visited) {
    visited[v] = 1;
    printf("%d ", v);
    AdjNode *cur = g->adj[v];
    while (cur) {
        if (!visited[cur->vertex]) dfs_visit(g, cur->vertex, visited);
        cur = cur->next;
    }
}

void graph_dfs(Graph *g, int start) {
    int visited[GRAPH_MAX_VERTICES] = {0};
    printf("DFS from %d: ", start);
    dfs_visit(g, start, visited);
    printf("\n");
}

void graph_print(Graph *g) {
    printf("Graph (%s, %d vertices):\n", g->directed ? "directed" : "undirected", g->num_vertices);
    for (int i = 0; i < g->num_vertices; i++) {
        printf("  %d:", i);
        AdjNode *cur = g->adj[i];
        while (cur) {
            printf(" -> %d(w=%d)", cur->vertex, cur->weight);
            cur = cur->next;
        }
        printf("\n");
    }
}
