#include <stdio.h>
#define MAX_SIZE 100

typedef struct {
    int id;
    int duration;
    int remaining;
    int quantum; } Process;

typedef struct {
    Process data[MAX_SIZE];
    int front;
    int rear;
    int size; } Queue;

int is_empty(Queue *q) {
    return q->size == 0; }

int is_full(Queue *q) {
    return q->size == MAX_SIZE; }

int enqueue(Queue *q, Process p) {
    if (is_full(q)) {
        printf("Queue is full\n");
        return 0; }

    q->data[q->rear] = p;
    q->rear = (q->rear + 1) % MAX_SIZE;
    q->size++;

    return 1; }

int dequeue(Queue *q, Process *p) {
    if (is_empty(q)) {
        printf("Queue is empty\n");
        return 0; }

    *p = q->data[q->front];
    q->front = (q->front + 1) % MAX_SIZE;
    q->size--;

    return 1; }

int peek_front(Queue *q, Process *p) {
    if (is_empty(q)) {
        printf("Queue is empty\n");
        return 0; }

    *p = q->data[q->front];

    return 1; }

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
            return 1; }

        p.remaining = p.duration;

        if (!enqueue(&q, p)) {
            return 1; } 
        }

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
            enqueue(&q, p); }
         else {
            long long waiting = time - p.duration;
            total_waiting += waiting;

            printf("P%d: waiting time = %lld\n",
                   p.id, waiting); }
    }

    printf("\nAverage waiting time = %.2lf\n",
           total_waiting / n);

    return 0; }