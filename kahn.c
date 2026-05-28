/* ============================================================
 * Mini Project: Kahn's Algorithm for Topological Sort
 * Algorithm   : Kahn's BFS-based Topological Sorting
 * Description : Uses a Queue to sort a DAG topologically
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>

#define MAX 100

// Queue structure using a circular array
typedef struct {
    int data[MAX];
    int front, rear, size;
} Queue;

// Initialize an empty queue
void initQueue(Queue *q) { 
    q->front = 0; 
    q->rear = -1; 
    q->size = 0; 
}

// Returns 1 if queue is empty, 0 otherwise
int isEmpty(Queue *q) { 
    return q->size == 0; 
}

// Enqueue a vertex into the queue
void enqueue(Queue *q, int val) {
    q->rear = (q->rear + 1) % MAX;  // Circular increment
    q->data[q->rear] = val;
    q->size++;
}

// Dequeue and return front vertex
int dequeue(Queue *q) {
    int val = q->data[q->front];
    q->front = (q->front + 1) % MAX;  // Circular increment
    q->size--;

    return val;
}

// Adjacency array graph representation
int adj[MAX][MAX];   // adj[u][i] = i-th neighbor of u
int adjCount[MAX];   // Number of neighbors for each vertex
int inDegree[MAX];   // In-degree of each vertex
int topoOrder[MAX];  // Stores the topological order

/* ============================================================
 * Function: kahnSort
 * Purpose : Perform Kahn's topological sort on the graph
 * Input   : int V — number of vertices
 * Output  : Prints topological order or detects cycle
 * ============================================================ */
void kahnSort(int V) {
    Queue q;
    initQueue(&q);
    int count = 0;

    // Step 1: Enqueue all vertices with in-degree 0
    for (int i = 0; i < V; i++)
        if (inDegree[i] == 0) enqueue(&q, i);

    // Step 2: Process queue until empty
    while (!isEmpty(&q)) {
        int u = dequeue(&q);          // Extract zero-in-degree vertex
        topoOrder[count++] = u;        // Add to result

        // Reduce in-degree of all neighbors
        for (int i = 0; i < adjCount[u]; i++) {
            int v = adj[u][i];
            inDegree[v]--;             // Remove edge u -> v
            if (inDegree[v] == 0)      // New zero-in-degree vertex
                enqueue(&q, v);
        }
    }

    // Step 3: Cycle detection
    if (count != V) {
        printf("Cycle detected! Graph is not a DAG.\n");
        return;
    }

    // Step 4: Print topological order
    printf("Topological Order: ");
    for (int i = 0; i < V; i++) 
        printf("%d ", topoOrder[i]);
    printf("\n");
}

// ============================================================
// Function: addEdge
// Purpose : Add a directed edge u -> v to the graph
// ============================================================
void addEdge(int u, int v) {
    adj[u][adjCount[u]++] = v;  // Add v to u's adjacency array
    inDegree[v]++;              // Increment in-degree of v
}

int main() {
    int V, E, u, v;

    printf("Enter number of vertices: ");
    scanf("%d", &V);

    printf("Enter number of edges: ");
    scanf("%d", &E);

    if(V <= 0 || E < 0) {
        printf("Invalid number of vertices or edges.\n");
        return 1;
    }


    printf("\nEnter directed edges (u v):\n");

    // Read all directed edges
    for (int i = 0; i < E; i++) {
        printf("Edge %d: ", i + 1);
        scanf("%d %d", &u, &v);

        addEdge(u, v);
    }

    printf("\n");
    kahnSort(V);

    return 0;
}