##### Міністерство освіти і науки України
##### Національний технічний університет України
##### «Київський політехнічний інститут імені Ігоря Сікорського»
##### Факультет інформатики та обчислювальної техніки

---

# Лабораторна робота №3
## з дисципліни «Структури даних та алгоритми»

---

##### Виконав
Студент групи: ІО-61  
Мулкіджанян Владислав Ігорович  
Номер у списку групи: 18

##### Перевірив
Русінов Володимир Володимирович

###### Київ 2026

---

## 1. Мета лабораторної роботи

Набуття практичних навичок реалізації та застосування черги на основі масиву фіксованого розміру й однозв'язного списку, порівняння цих способів реалізації.

## 2. Постановка задачі

Розв'язати задачу двома способами мовою C:

1. Реалізувати чергу на основі одновимірного кільцевого масиву фіксованого розміру.
2. Реалізувати чергу на основі однозв'язного списку з динамічним виділенням та звільненням пам'яті.

Забезпечити однакову прикладну логіку обох програм та узгоджений набір функцій черги: `enqueue`, `dequeue`, `peek_front`, `is_empty`, `is_full`. Операції додавання та видалення мають виконуватися за сталий час O(1). Передбачити обробку порожньої черги та переповнення масиву.

### Варіант 18

Чергою змоделювати планування процесів методом кругового обслуговування (Round Robin). Кожен процес має власну загальну тривалість виконання та індивідуальний квант часу. Якщо процес не завершився за відведений йому квант, він повертається в кінець черги.

Вивести порядок завершення процесів і визначити середній час очікування по всіх процесах.

У реалізації прийнято, що всі процеси надходять у момент часу 0.

---

## 3. Програмний код

### Програма 1

```c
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
```

### Програма 2

```c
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
```

---

## 4. Скріншоти

![](./images/Lab3_test_image.png)

---

## 5. Таблиця результатів

### Звичайний випадок роботи

| Процес | Тривалість виконання | Квант часу | Час очікування |
|--------|---------------------:|-----------:|---------------:|
|  P1    |  5                   |  2         |  6             |
|  P2    |  4                   |  3         |  5             |
|  P3    |  3                   |  1         |  9             |

Порядок завершення процесів: `P2 → P1 → P3`.

Середній час очікування: `(6 + 5 + 9) / 3 ≈ 6.67`.

### Результати перевірки обох програм

| Перевірка                                        | Перший спосіб               | Другий спосіб               |
|--------------------------------------------------|-----------------------------|-----------------------------|
| Звичайна робота                                  | Average waiting time = 6.67 | Average waiting time = 6.67 |
| Видалення з порожньої черги (n = 0)              | Queue is empty              | Queue is empty              |
| Додавання 101-го процесу до масиву місткістю 100 | Queue is full               | Не застосовується           |

---

## 8. Висновки

Під час виконання лабораторної роботи було досліджено принцип роботи черги та реалізовано алгоритм Round Robin з індивідуальним квантом часу для кожного процесу.

Розроблено дві програми мовою C: одну — на основі кільцевого масиву, іншу — на основі однозв’язного списку. Обидві реалізації дали однакові результати: процеси завершилися в порядку P2, P1, P3, а середній час очікування становив 6,67. Також перевірено коректність обробки порожньої та переповненої черги.

Основна відмінність між реалізаціями полягає у способі керування пам’яттю. Кільцевий масив має фіксований розмір, тоді як однозв’язний список дає змогу динамічно виділяти та звільняти пам’ять. В обох випадках операції додавання та видалення елементів мають часову складність O(1).

Отже, кільцевий масив доцільно використовувати, коли максимальна кількість елементів відома заздалегідь, а однозв’язний список — коли розмір черги може змінюватися під час виконання програми.
