#ifndef STACKS_QUEUES_H
#define STACKS_QUEUES_H

#include <stdio.h>
#include <stdlib.h>

typedef struct nodeStruct {
  void * data;
  struct nodeStruct *next;
} Node;

typedef struct queueStruct {
  Node *front, *rear;
  int queueSize;
  int errorCode;
} Queue;

typedef struct stackStruct {
  Node *top;
  int stackSize;
  int errorCode;
} Stack;

int getQueueErrorCode(Queue * queue);
Queue * queueInit();
int enqueue(void * data, Queue * queue);
void * dequeue(Queue * queue);
int getQueueSize(Queue * queue);
void freeQueue(Queue * queue);
void * peekQueueFront(Queue * queue);
void * peekQueueRear(Queue * queue);
int isEmptyQueue(Queue * queue);
void clearQueue(Queue * queue);

Stack * stackInit();
int push(void *data, Stack *stack);
void * pop(Stack *stack);
void * peek(Stack *stack);
int isEmptyStack(Stack *stack);
int stackSize(Stack *stack);
void freeStack(Stack *stack);

#endif