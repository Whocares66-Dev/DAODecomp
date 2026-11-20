#include <stdio.h>
struct FeslNode { FeslNode* next; };
struct FeslAllocator {
    virtual void f0(); virtual void f4(); virtual void f8(); virtual void fC();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void Free(void*, int);
};
extern FeslAllocator* DAT_00C1D9E0;
struct FeslList { int count; FeslNode* head; FeslNode* tail; };
// Removes and frees the first node of a list.
// FUNCTION: 0x00420E20
void __fastcall FUN_00420E20(FeslList* list) {
    if (list->head) {
        FeslNode* next = list->head->next;
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        DAT_00C1D9E0->Free(list->head, 0);
        list->head = next;
        if (!next) list->tail = 0;
        --list->count;
    }
}

