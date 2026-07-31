#include <stdio.h>

#define SIZE 100 // 큐의 최대 크기

typedef int element; // 큐에 저장될 데이터 타입

typedef struct Queue {
    element data[SIZE]; // 고정 크기의 배열
    int front;
    int rear;
    int capacity;
} Queue;

int init_queue(Queue *q) {
    q->front = 0;
    q->rear = 0;
    q->capacity = SIZE;
    return 0; // 큐 초기화 성공
}

int is_empty(Queue *q) {
    return q->front == q->rear;
}

int is_full(Queue *q) {
    return (q->rear + 1) % q->capacity == q->front;
}

int enqueue(Queue *q, element item) {
    if (is_full(q)) {
        printf("Queue is full!\n");
        return -1; // 큐가 가득 찼을 때
    }
    q->data[q->rear] = item;
    q->rear = (q->rear + 1) % q->capacity;
    return 0; // 성공적으로 추가됨
}

int dequeue(Queue *q, element *item) {
    if (is_empty(q)) {
        printf("Queue is empty!\n");
        return -1; // 큐가 비었을 때
    }
    *item = q->data[q->front];
    q->front = (q->front + 1) % q->capacity;
    return 0; // 성공적으로 제거됨
}

void peek(Queue *q, element *item) {
    if (is_empty(q)) {
        printf("Queue is empty!\n");
        return; // 큐가 비었을 때
    }
    *item = q->data[q->front];
    printf("Front element is: %d\n", *item);
}

int main() {
    element item;
    Queue q;
    init_queue(&q);
    peek(&q, &item); // 큐의 맨 앞 요소 확인
    enqueue(&q, 10); // 10 추가
    enqueue(&q, 20); // 20 추가
    enqueue(&q, 30); // 30 추가 
    peek(&q, &item); // 큐의 맨 앞 요소 확인
    dequeue(&q, &item); // 10 제거
    peek(&q, &item); // 큐의 맨 앞 요소 확인
    dequeue(&q, &item); // 20 제거
    peek(&q, &item); // 큐의 맨 앞 요소 확인
    dequeue(&q, &item); // 30 제거
    is_full(&q) ? printf("Queue is full\n") : printf("Queue is not full\n");

    return 0;
}