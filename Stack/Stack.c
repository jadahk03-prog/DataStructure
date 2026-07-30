#include <stdio.h> 
#define STACK_SIZE 100 // 스택 사이즈

typedef int element; // 스택에 저장될 데이터 타입

typedef struct{
    element data[STACK_SIZE]; // 스택 배열
    int top; // 스택의 최상단 인덱스
} Stack;

int is_empty(Stack *s){
    return s->top == -1;
}

int is_full(Stack *s){
    return s->top == STACK_SIZE - 1;
}

int push(Stack *s, element item){
    if(is_full(s)){
        printf("Stack is full!\n");
        return -1; // 스택이 가득 찼을 때
    }
    s->data[++(s->top)] = item; // 아이템을 스택에 추가
    return 0; // 성공적으로 추가됨
}

int pop(Stack *s, element *item){
    if(is_empty(s)){
        printf("Stack is empty!\n");
        return -1; // 스택이 비었을 때
    }
    *item = s->data[(s->top)--]; // 스택의 최상단 요소를 꺼냄
    return 0; // 성공적으로 꺼냄
}

int peek(Stack *s, element *item){
    if(is_empty(s)){
        printf("Stack is empty!\n");
        return -1; // 스택이 비었을 때
    }
    *item = s->data[s->top]; // 스택의 최상단 요소를 확인
    printf("Top element is: %d\n", *item);
    return 0; // 성공적으로 확인됨
}

int main() {
    Stack s;
    s.top = -1; // 스택 초기화

    push(&s, 10);  //10 추가
    push(&s, 20); // 20 추가
    push(&s, 30); // 30 추가
    is_empty(&s) ? printf("Stack is empty\n") : printf("Stack is not empty\n");
    is_full(&s) ? printf("Stack is full\n") : printf("Stack is not full\n");
    peek(&s, &(element){0}); // 최상단 요소 확인
    pop(&s, &(element){0});
    pop(&s, &(element){0});
    peek(&s, &(element){0});
    pop(&s, &(element){0});
    is_empty(&s) ? printf("Stack is empty\n") : printf("Stack is not empty\n");
    is_full(&s) ? printf("Stack is full\n") : printf("Stack is not full\n");
}