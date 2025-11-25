#ifndef BITVECTOR_H__
#define BITVECTOR_H__

typedef struct {
  unsigned char *bits;
  unsigned sz;
} bitvector;

void bvcreate(bitvector *, const unsigned);
void bvdestroy(bitvector *);
void flipbit(bitvector *, const unsigned);
unsigned getbit(const bitvector, const unsigned);
void setbit(bitvector *, const unsigned);

#endif
