#include <stdio.h>
#include "linked_list.h"
#include "doubly_linked_list.h"
#include "stack.h"
#include "queue.h"
#include "bst.h"
#include "hash_table.h"
#include "heap.h"
#include "graph.h"

static void separator(const char *title) {
    printf("\n=== %s ===\n", title);
}

static void demo_linked_list(void) {
    separator("Lista Ligada Simples");
    LinkedList *list = ll_create();

    ll_push_back(list, 10);
    ll_push_back(list, 20);
    ll_push_back(list, 30);
    ll_push_front(list, 5);
    ll_print(list);

    printf("Contém 20? %s\n", ll_contains(list, 20) ? "sim" : "não");
    printf("Removendo 20...\n");
    ll_remove(list, 20);
    ll_print(list);

    printf("Pop front: %d\n", ll_pop_front(list));
    ll_print(list);

    ll_destroy(list);
}

static void demo_doubly_linked_list(void) {
    separator("Lista Duplamente Ligada");
    DoublyLinkedList *list = dll_create();

    dll_push_back(list, 1);
    dll_push_back(list, 2);
    dll_push_back(list, 3);
    dll_push_front(list, 0);
    dll_print(list);
    dll_print_reverse(list);

    printf("Pop back: %d\n", dll_pop_back(list));
    printf("Pop front: %d\n", dll_pop_front(list));
    dll_print(list);

    dll_destroy(list);
}

static void demo_stack(void) {
    separator("Pilha (Stack)");
    Stack *s = stack_create();

    stack_push(s, 100);
    stack_push(s, 200);
    stack_push(s, 300);
    printf("Topo: %d | Tamanho: %d\n", stack_peek(s), stack_size(s));

    while (!stack_is_empty(s))
        printf("Pop: %d\n", stack_pop(s));

    stack_destroy(s);
}

static void demo_queue(void) {
    separator("Fila (Queue)");
    Queue *q = queue_create();

    queue_enqueue(q, 10);
    queue_enqueue(q, 20);
    queue_enqueue(q, 30);
    printf("Frente: %d | Tamanho: %d\n", queue_peek(q), queue_size(q));

    while (!queue_is_empty(q))
        printf("Dequeue: %d\n", queue_dequeue(q));

    queue_destroy(q);
}

static void demo_bst(void) {
    separator("Árvore Binária de Busca (BST)");
    BST *tree = bst_create();
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < n; i++) bst_insert(tree, values[i]);

    bst_inorder(tree);
    bst_preorder(tree);
    bst_postorder(tree);

    printf("Min: %d | Max: %d\n", bst_min(tree), bst_max(tree));
    printf("Contém 40? %s\n", bst_contains(tree, 40) ? "sim" : "não");

    printf("Removendo 30...\n");
    bst_remove(tree, 30);
    bst_inorder(tree);

    bst_destroy(tree);
}

static void demo_hash_table(void) {
    separator("Tabela Hash");
    HashTable *ht = ht_create();

    ht_insert(ht, "maça",   1);
    ht_insert(ht, "banana", 2);
    ht_insert(ht, "cereja", 3);
    ht_insert(ht, "data",   4);

    ht_print(ht);

    int val;
    if (ht_get(ht, "banana", &val))
        printf("banana -> %d\n", val);

    ht_insert(ht, "banana", 99);
    if (ht_get(ht, "banana", &val))
        printf("banana (atualizado) -> %d\n", val);

    printf("Removendo 'cereja'...\n");
    ht_remove(ht, "cereja");
    printf("Contém 'cereja'? %s\n", ht_contains(ht, "cereja") ? "sim" : "não");

    ht_destroy(ht);
}

static void demo_heap(void) {
    separator("Heap (Min-Heap e Max-Heap)");
    int values[] = {42, 7, 15, 3, 99, 1, 23};
    int n = sizeof(values) / sizeof(values[0]);

    Heap *min_heap = heap_create(1);
    Heap *max_heap = heap_create(0);

    for (int i = 0; i < n; i++) {
        heap_insert(min_heap, values[i]);
        heap_insert(max_heap, values[i]);
    }

    printf("Min-Heap (ordem crescente): ");
    while (!heap_is_empty(min_heap)) printf("%d ", heap_extract(min_heap));
    printf("\n");

    printf("Max-Heap (ordem decrescente): ");
    while (!heap_is_empty(max_heap)) printf("%d ", heap_extract(max_heap));
    printf("\n");

    heap_destroy(min_heap);
    heap_destroy(max_heap);
}

static void demo_graph(void) {
    separator("Grafo (Lista de Adjacência)");
    Graph *g = graph_create(6, 0);

    graph_add_edge(g, 0, 1, 1);
    graph_add_edge(g, 0, 2, 1);
    graph_add_edge(g, 1, 3, 1);
    graph_add_edge(g, 1, 4, 1);
    graph_add_edge(g, 2, 5, 1);

    graph_print(g);
    graph_bfs(g, 0);
    graph_dfs(g, 0);

    graph_destroy(g);
}

int main(void) {
    printf("╔══════════════════════════════════════╗\n");
    printf("║   Estruturas de Dados em C           ║\n");
    printf("╚══════════════════════════════════════╝\n");

    demo_linked_list();
    demo_doubly_linked_list();
    demo_stack();
    demo_queue();
    demo_bst();
    demo_hash_table();
    demo_heap();
    demo_graph();

    printf("\nConcluído.\n");
    return 0;
}
