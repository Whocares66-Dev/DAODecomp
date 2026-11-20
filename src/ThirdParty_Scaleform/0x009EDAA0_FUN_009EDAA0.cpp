struct Value { float x, y; unsigned z; };
struct Buffer { unsigned count, capacity; int unk8; Value** blocks; void FUN_009EDA30(unsigned index); };
struct FUN_009EDAA0_Type { int pad0[0x11]; Buffer buffer; unsigned Add(float a, float b, unsigned c); };
// Appends a three-component value to a chunked buffer.
// FUNCTION: 0x009EDAA0
unsigned FUN_009EDAA0_Type::Add(float a, float b, unsigned c) {
    Value v = {a,b,c};
    Buffer* s = &buffer;
    unsigned index = s->count >> 6;
    if (index >= s->capacity) s->FUN_009EDA30(index);
    s->blocks[index][s->count & 63] = v;
    ++s->count;
    return ((volatile Buffer*)s)->count - 1;
}

