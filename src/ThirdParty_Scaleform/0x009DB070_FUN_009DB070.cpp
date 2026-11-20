typedef struct { int unk0; void* object; } Entry;
typedef struct { Entry* entries; unsigned count; } Array;
// Calls active objects and stops if the array shrinks past the current entry.
// FUNCTION: 0x009DB070
void __fastcall FUN_009DB070(Array* self, void*, int a, int b) {
    unsigned count = self->count;
    for (unsigned i = 0; i < count; ++i) {
        void* object = self->entries[i].object;
        
        if (((bool (__thiscall *)(void*))(*(void***)object)[3])(object)) {

            ((void (__thiscall *)(void*, int, int))(*(void***)object)[34])(object, a, b);
            if (i + 1 >= self->count) return;
        }
    }
}


