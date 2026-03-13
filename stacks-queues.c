#include "stacks-queues.h"

int getQueueErrorCode(Queue * queue) {
  if (!queue) return 1;
  return queue->errorCode;
}

Queue * queueInit() {
  Queue * newQueue;
  if (!(newQueue = malloc(sizeof(Queue)))) return NULL;
  newQueue->front = NULL;
  newQueue->rear = NULL;
  newQueue->queueSize = 0;
  newQueue->errorCode = 0;
  return newQueue;
}

int enqueue(void * data, Queue * queue) {
  if (!queue) return 1;

  Node * newNode;
  if (!(newNode = malloc(sizeof(Node)))) {
    queue->errorCode = 1;
    return 1;
  }

  newNode->data = data;
  newNode->next = NULL;

  if (queue->front == NULL) {
    queue->front = queue->rear = newNode;
  } else {
    queue->rear->next = newNode;
    queue->rear = newNode;
  }

  queue->queueSize += 1;
  queue->errorCode = 0;
  return 0;
}

void * dequeue(Queue * queue) {
  if (!queue) return NULL;
  if (queue->front == NULL) {
    queue->errorCode = 2;
    return NULL;
  }

  void * data = queue->front->data; // Store value to return

  Node * temp = queue->front;
  queue->front = queue->front->next;
  free(temp);
  queue->queueSize -= 1;

  if (queue->front == NULL) {
    queue->rear = NULL;
  }

  queue->errorCode = 0;
  return data;
}

int getQueueSize(Queue * queue) {
  if (!queue) return 0;
  queue->errorCode = 0;
  return queue->queueSize;
}

void freeQueue(Queue * queue) {
  if (!queue) return;
  while (queue->front != NULL) {
    dequeue(queue);
  }
  free(queue);
}

void * peekQueueFront(Queue * queue) {
  if (!queue) return NULL;
  if (queue->front == NULL) {
    queue->errorCode = 2;
    return NULL;
  }
  queue->errorCode = 0;
  return queue->front->data;
}

void * peekQueueRear(Queue * queue) {
  if (!queue) return NULL;
  if (queue->front == NULL) {
    queue->errorCode = 2;
    return NULL;
  }
  queue->errorCode = 0;
  return queue->rear->data;
}

int isEmptyQueue(Queue * queue) {
  if (!queue) return 1;
  queue->errorCode = 0;
  return (queue->front == NULL);
}

void clearQueue(Queue * queue) {
  if (!queue) return;
  while (queue->front != NULL) {
    dequeue(queue);
  }
  queue->errorCode = 0;
}

Stack * stackInit() {
  Stack * newStack;
  if (!(newStack = malloc(sizeof(Stack)))) return NULL;
  newStack->stackSize = 0;
  newStack->top = NULL;
  newStack->errorCode = 0;
  return newStack;
}

int push(void *data, Stack *stack) {
  if (!stack) return 1;

  Node * newNode;
  if (!(newNode = malloc(sizeof(Node)))) {
    stack->errorCode = 1;
    return 1;
  }

  newNode->data = data;
  newNode->next = stack->top;
  stack->top = newNode;

  stack->stackSize += 1;
  stack->errorCode = 0;
  return 0;
}

void * pop(Stack *stack) {
  if (!stack) return NULL;
  if (stack->top == NULL) {
    stack->errorCode = 2;
    return NULL;
  }

  Node * temp = stack->top;
  void * tempData = stack->top->data;
  stack->top = stack->top->next;
  free(temp);

  stack->stackSize -= 1;
  stack->errorCode = 0;
  return tempData;
}

void * peek(Stack *stack) {
  if (!stack) return NULL;
  if (stack->top == NULL) {
    stack->errorCode = 2;
    return NULL;
  }
  stack->errorCode = 0;
  return stack->top->data;
}

int isEmptyStack(Stack *stack) {
  if (!stack) return 1;
  stack->errorCode = 0;
  if (stack->top == NULL) return 1;
  else return 0;
}

int stackSize(Stack *stack) {
  if (!stack) return 0;
  stack->errorCode = 0;
  return stack->stackSize;
}

void freeStack(Stack *stack) {
  if (!stack) return;
  while (stack->top != NULL) {
    pop(stack);
  }
  free(stack);
}
