#include <stdio.h>
#include <stdlib.h>

typedef int element; //연결리스트의 원소

typedef struct Node{
     element data;
     struct Node* next; //다음노드의 주소를 가르키는 포인터
} Node;

void init(Node** head) { //연결리스트 초기화, NULL로 두어 빈 리스트를 나타냄
    *head = NULL;
}

int isEmpty(Node* head) { //NULL이면 비어있음(1), 아니면 비어있지 않음(0)
    return head == NULL;
}

int size(Node* head) { //연결리스트의 크기 반환, NULL일 때까지 노드를 순회하여 개수 파악
    int count = 0;
    Node* current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

void insert(Node** head, element data) { //새로운 노드를 생성하고 리스트의 맨 앞에 삽입
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = *head; // 기존 첫 노드를 새 노드의 다음 노드로 설정
    *head = newNode; // head 포인터가 새 노드를 가르킴
}

void deleteNode(Node** head, element del_data) {
    Node* current = *head; // 현재 노드를 가리키는 포인터
    Node* previous = NULL; // 현재 노드의 이전 노드를 가리키는 포인터

    while (current != NULL && current->data != del_data) { // 삭제할 데이터를 찾을 때까지 순회
        previous = current;
        current = current->next;
    }

    if (current == NULL) { // 삭제할 데이터가 리스트에 없는 경우
        return; 
    }

    if (previous == NULL) {
        *head = current->next; // 삭제할 노드가 첫 번째 노드인 경우 (head 포인터를 다음 노드로 이동)
    } else {
        previous->next = current->next; // 삭제할 노드가 중간이나 끝에 있는 경우 (이전 노드가 다음 노드를 바로 가리키게 우회)
    }

    free(current); // 연결끊고 메모리 해제
}

void printList(Node* head) {
    Node* current = head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

void freeList(Node** head) { // 연결리스트의 모든 노드를 해제하고 head를 NULL로 설정
    Node* current = *head;
    Node* nextNode;

    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }

    *head = NULL; // head를 NULL로 설정하여 리스트가 비어있음을 나타냄
}


int main() {
    Node* myHead = NULL;
    
    // 1. 초기화
    init(&myHead);
    printf("비어있나요? %s (크기: %d)\n", isEmpty(myHead) ? "네" : "아니오", size(myHead));

    // 2. 데이터 삽입 (역순으로 쌓입니다)
    insert(&myHead, 10);
    insert(&myHead, 20);
    insert(&myHead, 30);
    printf("삽입 후 리스트: ");
    printList(myHead);
    printf("비어있나요? %s (크기: %d)\n", isEmpty(myHead) ? "네" : "아니오", size(myHead));

    // 3. 데이터 삭제
    printf("\n--- 20 삭제 시도 ---\n");
    deleteNode(&myHead, 20);
    printList(myHead);

    // 4. 전체 메모리 해제
    freeList(&myHead);
    printf("메모리 해제 후 리스트: ");
    printList(myHead);

    return 0;
}