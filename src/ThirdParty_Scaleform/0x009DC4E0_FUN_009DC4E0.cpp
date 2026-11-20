#include <string.h>
struct Element { int a,b,c,d,e,f,g,h,i; char j; };
struct Array {
    Element* data;
    unsigned size;
    void FUN_00991A30(unsigned);
    void FUN_009DC4E0(unsigned, const Element&);
};
// Inserts an element into the array, shifting subsequent elements.
// FUNCTION: 0x009DC4E0
void Array::FUN_009DC4E0(unsigned index, const Element& value) {
    FUN_00991A30(size + 1);
    if (index < size - 1)
        memmove(data + index + 1, data + index, (size - index - 1) * sizeof(Element));
    Element* p = data + index;
    if (p) {
        p->a=value.a; p->b=value.b; p->c=value.c; p->d=value.d; p->e=value.e;
        p->f=value.f; p->g=value.g; p->h=value.h; p->i=value.i; p->j=value.j;
    }
}
