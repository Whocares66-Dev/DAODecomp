struct FeslRecord { int data[23]; };
struct FeslArray { FeslRecord* first; FeslRecord* last; FeslRecord* end; void FUN_0042E7F0(FeslRecord*, FeslRecord*); void FUN_004215A0(void*, int); };
void* __stdcall FUN_0042A2D0(unsigned);
FeslRecord** FUN_00425BC0(FeslRecord**, FeslRecord*, FeslRecord*, FeslRecord*, FeslRecord*);


// Inserts a 92-byte record into the array, growing it when necessary.
// FUNCTION: 0x0042EE30
void __fastcall FUN_0042EE30(FeslArray* self, void*, FeslRecord* pos, FeslRecord* value) {
    FeslRecord* last = self->last;

    if (last != self->end) {
        FeslRecord* source = value;
        FeslRecord* insertion = pos;
        if (source >= insertion && source < last) ++source;
        if (last) *last = *(last - 1);
        FeslRecord* q = self->last;
        FeslRecord* p = q - 1;
        while (p != insertion) { --p; --q; *q = *p; }
        *insertion = *source;
        ++self->last;
    } else {
        int count = last - self->first;
        int capacity = count ? count * 2 : 1;
        FeslRecord* allocation = (FeslRecord*)FUN_0042A2D0(capacity);
        FeslRecord* inserted;
        FeslRecord* first = self->first;
        FUN_00425BC0(&inserted, first, (FeslRecord* volatile&)pos, allocation, pos);
        FeslRecord* output = inserted;
        if (output) *output = *value;
        FeslRecord* next = output + 1;
        FeslRecord* suffixEnd = self->last;
        FUN_00425BC0(&pos, pos, suffixEnd, next, (FeslRecord* volatile&)pos);
        self->FUN_0042E7F0(self->first, self->last);
        self->FUN_004215A0(self->first, self->end - self->first);
        self->first = allocation;
        self->end = allocation + capacity;
        self->last = pos;
    }
}





