extern void* __fastcall FUN_00420DC0(int*, void*, unsigned);
extern int DAT_00AE59C0;
extern int DAT_00AE59D0;
struct Node12 { int* vtable; Node12* next; int unk8; };
struct Node36 { int* vtable; Node36* next; int unk8[7]; };
// Allocates a block of nodes and links them into a free list.
// FUNCTION: 0x00442B40
void __fastcall FUN_00442B40(char* self, void* unused, unsigned count) {
    if (self[4]) {
        unsigned size = count * 12;
        Node12* base = (Node12*)FUN_00420DC0((int*)(self + 0x20), unused, size);
        Node12* p;
        unsigned i = count - 1;
        if (i > 0) {
          p = base;
          do {
            if (p) p->vtable = &DAT_00AE59C0;
            p->next = p + 1;

            ++p;
          } while (--i);
        }
        p = (Node12*)((char*)&base[count - 1]);
        if (p) p->vtable = &DAT_00AE59C0;
        ((Node12*)((char*)&base[count - 1]))->next = 0;
    } else {
        unsigned size = count * 36;
        Node36* base = (Node36*)FUN_00420DC0((int*)(self + 0x20), unused, size);
        Node36* p;
        unsigned i = count - 1;
        if (i > 0) {
          p = base;
          do {
            if (p) p->vtable = &DAT_00AE59D0;
            p->next = p + 1;

            ++p;
          } while (--i);
        }
        p = (Node36*)((char*)&base[count - 1]);
        if (p) p->vtable = &DAT_00AE59D0;
        ((Node36*)((char*)&base[count - 1]))->next = 0;
    }
}




