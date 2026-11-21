extern void* __fastcall FUN_00420DC0(int*, void*, unsigned);
extern int DAT_00AE59C0;
extern int DAT_00AE59B0;
struct Node12 { int* vtable; Node12* next; int unk8; };
struct Node264 { int* vtable; Node264* next; int unk8[64]; };
// Allocates a block of nodes and links them into a free list.
// FUNCTION: 0x00442A80
void __fastcall FUN_00442A80(char* self, void* unused, unsigned count) {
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
        unsigned size = count * 264;
        Node264* base = (Node264*)FUN_00420DC0((int*)(self + 0x20), unused, size);
        Node264* p;
        unsigned i = count - 1;
        if (i > 0) {
          p = base;
          do {
            if (p) p->vtable = &DAT_00AE59B0;
            p->next = p + 1;

            ++p;
          } while (--i);
        }
        p = (Node264*)((char*)&base[count - 1]);
        if (p) p->vtable = &DAT_00AE59B0;
        ((Node264*)((char*)&base[count - 1]))->next = 0;
    }
}






