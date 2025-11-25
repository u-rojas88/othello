#include <stdlib.h>
#include <assert.h>

#include "queue.h"

void static shift(queue *);

void
shift(queue *q)
{
  for (int i = 1; i < q->size; ++i)
    memcpy((char *)q->items + (i-1) * q->itemsize, (char *)q->items + i * q->itemsize, q->itemsize);
}

void
createqueue(queue *q, const int itemsize)
{
  assert(itemsize > 0);
  q->itemsize = itemsize;
  q->size = 0;
  q->capacity = CAPACITY;
  q->items = malloc(itemsize * CAPACITY);
  assert(q->items != NULL);
}

void
destroyqueue(queue *q)
{
  free(q->items);
}

void
enqueue(queue *q, const void *src)
{
  void *dest;

  if (q->size == q->capacity) {
    q->capacity *= 2;
    realloc(q->items, src, q->itemsize * q->capacity);
    assert(q->items != NULL);
  }
  dest = (char *)q->items + q->size * q->itemsize;
  memcpy(dest, src, q->itemsize);
  q->size++;
}

void
dequeue(queue *q, void *dest)
{
  void *src;

  assert(q->size > 0);
  src = (char *)q->items + q->size * q->itemsize;
  memcpy(dest, src, q->itemsize);
  shift(q);
  q->size--;
}
