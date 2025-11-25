#ifndef QUEUE_H__
#define QUEUE_H__

#define CAPACITY 10

typedef struct {
  void *items;
  int itemsize;
  int size;
  int capacity;
} queue;

void createqueue(queue *, const int);
void destroyqueue(queue *);
void enqueue(queue *, const void *);
void dequeue(queue *, void *);

#endif

