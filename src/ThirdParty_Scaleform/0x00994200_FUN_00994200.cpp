#include <intrin.h>
struct Color { unsigned char a,b,c,d; };
struct Entry { Color color; int pad[2]; unsigned char flags; };
struct State { int pad[6]; unsigned char a,b; };
struct CacheObject { int pad[7]; State* unk1C; Entry* FUN_00994110(); void FUN_00994200(int value); };
// Updates the stored value and invalidates two state flags when it changes.
// FUNCTION: 0x00994200
void CacheObject::FUN_00994200(int value) {
    Entry* entry = (Entry*)((char*)FUN_00994110() + 0x18);
    Color zero;
    Color* current;
    if ((*(unsigned char*)((char*)entry + 12) & 8)) current = &entry->color;
    else { zero.c = 0; zero.b = 0; zero.a = 0; zero.d = 0; current = &zero; }
    if (*(int*)current != value) {
        _ReadWriteBarrier();
        *(unsigned char*)((char*)entry + 12) |= 8;
        *(int*)&entry->color = value;
        State* state = unk1C;
        state->a = 0; state->b = 0;
    }
}






