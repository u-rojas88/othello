#include <stdio.h>
#include <stdlib.h>

#include "bitvector.h"

static unsigned getbyte(const bitvector, unsigned);
static unsigned char mask(const unsigned);

unsigned
getbyte(const bitvector bv, unsigned index)
{
  index >>= 3;
  if (index > bv.sz) {
    printf("getbyte error: index out of range\n");
    exit(1);
  }
  
  return index;
}

unsigned char
mask(const unsigned index)
{
  return 0x01 << (index & 0x07);
}

void
bvcreate(bitvector *bv, const unsigned sz)
{
  bv->bits = malloc(sz * sizeof(unsigned char));
  bv->sz = sz;
}

void
bvdestroy(bitvector *bv)
{
  free(bv->bits);
}

void
flipbit(bitvector *bv, const unsigned index)
{
  *(bv->bits + getbyte(*bv, index)) ^= mask(index);
}

unsigned
getbit(const bitvector bv, const unsigned index)
{
  return *(bv.bits + getbyte(bv, index)) & mask(index);
}

void
setbit(bitvector *bv, const unsigned index)
{
  *(bv->bits + getbyte(*bv, index)) |= mask(index);
}

