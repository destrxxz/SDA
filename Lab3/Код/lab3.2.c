#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    int duration;
    int remaining;
    int quantum; } Process;

typedef struct Node {
    Process data;
    struct Node *next; } Node;

typedef struct {
    Node *front;
    Node *rear; } Queue;

int is_empty(Queue *q) {
    return q->front == NULL; }

int is_full(Queue *q) {
    return 0; }

int enqueue(Queue *q, Process p) {
    Node *node = malloc(sizeof(Node));

    if (node == NULL) {
        printf("Memory allocation failed\n");
        return 0; }

    node->data = p;
    node->next = NULL;

    if (is_empty(q)) {
        q->front = node; } 
    else {
        q->rear->next = node; }

    q->rear = node;

    return 1; }

int dequeue(Queue *q, Process *p) {
    if (is_empty(q)) {
        printf("Queue is empty\n");
        return 0; }

    Node *node = q->front;

    *p = node->data;
    q->front = node->next;

    if (q->front == NULL) {
        q->rear = NULL; }

    free(node);

    return 1; }

int peek_front(Queue *q, Process *p) {
    if (is_empty(q)) {
        printf("Queue is empty\n");
        return 0; }

    *p = q->front->data;

    return 1; }

void clear_queue(Queue *q) {
    Process p;

    while (!is_empty(q)) {
        dequeue(q, &p); } }

int main(void) {
    Queue q = {0};
    int n;
    long long time = 0;
    double total_waiting = 0;

    printf("Number of processes: ");

    if (scanf("%d", &n) != 1 || n < 0) {
        printf("Invalid input\n");
        return 1; }

    if (n == 0) {
        Process p;
        dequeue(&q, &p);
        return 0; }

    for (int i = 1; i <= n; i++) {
        Process p;

        p.id = i;

        printf("Process %d (duration, quantum): ", i);

        if (scanf("%d %d", &p.duration, &p.quantum) != 2 ||
            p.duration <= 0 || p.quantum <= 0) {
            printf("Invalid input\n");
            clear_queue(&q);
            return 1; }

        p.remaining = p.duration;

        if (!enqueue(&q, p)) {
            clear_queue(&q);
            return 1; } }

    printf("\nCompletion order:\n");

    while (!is_empty(&q)) {
        Process p;
        dequeue(&q, &p);

        int execution;

        if (p.remaining > p.quantum) {
            execution = p.quantum; } 
        else {
            execution = p.remaining; }

        time += execution;
        p.remaining -= execution;

        if (p.remaining > 0) {
            if (!enqueue(&q, p)) {
                clear_queue(&q);
                return 1; } } 
            else {
            long long waiting = time - p.duration;
            total_waiting += waiting;

            printf("P%d: waiting time = %lld\n",
                   p.id, waiting); } }

    printf("\nAverage waiting time = %.2lf\n",
           total_waiting / n);

    return 0; }