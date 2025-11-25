#ifndef STACK_H__
#define STACK_H__

#define CAPACITY  10

typedef struct {
  void *items;
  int itemsize;
  int size;
  int capacity;
} stack;

void createstack(stack *, const int);
void destroystack(stack *);
void push(stack *, const void *);
void pop(stack *, void *);

#endif
