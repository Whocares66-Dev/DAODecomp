struct Entry { unsigned a, b, c; };
struct Buffer { unsigned count, capacity, unk08; Entry** chunks; void FUN_009EDA30(unsigned); };
struct FUN_009EDB10_Class { int pad0[22]; Buffer buffer; void FUN_009EDB10(unsigned, unsigned, unsigned); };
__forceinline void Append(Buffer* p, Entry e) {
 unsigned index = p->count >> 6;
 if (index >= p->capacity) p->FUN_009EDA30(index);
 p->chunks[index][p->count & 63] = e;
 ++p->count;
}
// Appends three values to the segmented buffer.
// FUNCTION: 0x009EDB10
void FUN_009EDB10_Class::FUN_009EDB10(unsigned first, unsigned second, unsigned third) {
 Entry e = { first, second, third };
 Append(&buffer, e);
}
