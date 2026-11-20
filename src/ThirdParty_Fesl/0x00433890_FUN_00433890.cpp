namespace Fesl {
class Allocator {
public:
    static Allocator* GetInstance();
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void Free(void*, int);
};
}
void __stdcall FUN_0041CEC0(void*, int);

struct Entry { char* first; char* last; char* end; int unkC; };
struct List { Entry** first; Entry** last; Entry** end; int unkC; };
// Releases each entry, its backing storage, and the containing list.
// FUNCTION: 0x00433890
void __fastcall FUN_00433890(List** self) {
    if (*self) {
        List* list = *self;
        Entry** end = list->last;
        for (Entry** p = list->first; p != end; ++p) {
            Entry* entry = *p;
            char* first = entry->first;
            if (entry->end - first > 1 && first)
                ((void (__thiscall *)(int*, void*, int))FUN_0041CEC0)(&entry->unkC, first, entry->end - first);
            Fesl::Allocator::GetInstance()->Free(*p, 0);
        }
        list = *self;
        if (list->first)
            ((void (__thiscall *)(int*, void*, int))FUN_0041CEC0)(&list->unkC, list->first, (list->end - list->first) * 4);
        Fesl::Allocator::GetInstance()->Free(*self, 0);
        *self = 0;
    }
}



