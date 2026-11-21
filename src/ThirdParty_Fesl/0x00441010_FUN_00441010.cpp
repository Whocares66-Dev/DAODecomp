namespace Fesl { struct FeslDate { void FUN_004407C0(); }; }
struct FeslTail10 { void FUN_0043CE70(); };
struct FeslAlloc { int value; void FUN_0041CEC0(void*, int); };
struct Elem { char* first; char* last; char* cap; FeslAlloc alloc; Fesl::FeslDate date; char pad[0x53]; };
struct State { char pad[0xe0]; Elem* first; Elem* last; };
Elem* FUN_00440A60(Elem*, Elem*, Elem*);
void __stdcall FUN_0041CEC0(void*, int);
// Cleans the records and removes those without entries.
// FUNCTION: 0x00441010
void __fastcall FUN_00441010(State* s) {
    Elem* p = s->first;
    Elem* end = s->last;
    for (; p != end; ++p) p->date.FUN_004407C0();
    p = s->first;
    while (p != s->last) {
        Elem* next = p + 1;
        if ((*(char**)((char*)p + 0x54) - *(char**)((char*)p + 0x50)) / 0x88 == 0) {
            if (next < s->last) FUN_00440A60(next, s->last, p);
            --s->last;
            Elem* q = s->last;
            ((FeslTail10*)((char*)q + 0x10))->FUN_0043CE70();
            int n = q->cap - q->first;
            if (n > 1 && q->first) q->alloc.FUN_0041CEC0(q->first,n);
        } else ++p;
    }
}



