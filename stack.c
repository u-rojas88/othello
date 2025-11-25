#include <stdlib.h>
#include <assert.h>

#include "stack.h"

void
createstack(stack *s, const int itemsize)
{
  assert(itemsize > 0);
  s->itemsize = itemsize;
  s->size = 0;
  s->capacity = CAPACITY;
  s->items = malloc(CAPACITY * itemsize);
  assert(s->items != NULL);
}

void
destroystack(stack *s)
{
  free(s->items);
}

void
push(stack *s, const void *src)
{
  void *dest;

  if (s->size == s->capacity) {
    s->capacity *= 2;
    realloc(s->items, s->itemsize * s->capacity);
    assert(s->items != NULL);
  }
  dest = (char *)s->items + s->size * s->itemsize;
  memcpy(dest, src, s->itemsize);
  s->size++;
}

void
pop(stack *s, void *dest)
{
  void *src;
  
  assert(s->size > 0);
  s->size--;
  src = (char *)s->items + s->size * s->itemsize;
  memcpy(dest, src, s->itemsize);
}
