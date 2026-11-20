struct Entry { unsigned a, b, c; };
struct Data { int pad[45]; unsigned* values; int padB8[5]; unsigned* indices; int padD0[3]; Entry** pages; };
// Swaps values and indices for each entry in the range.
// FUNCTION: 0x009E3FE0
void __fastcall FUN_009E3FE0(Data* self, void*, unsigned start, unsigned end) {
    for (; start < end; ++start) {
        Entry* e = &self->pages[start >> 6][start & 63];
        unsigned* b = &self->values[self->indices[e->b]];
        unsigned* a = &self->values[self->indices[e->a]];
        unsigned t = *a; *a = *b; *b = t;
        unsigned* d = &self->indices[e->b];
        unsigned* c = &self->indices[e->a];
        t = *c; *c = *d; *d = t;
    }
}

