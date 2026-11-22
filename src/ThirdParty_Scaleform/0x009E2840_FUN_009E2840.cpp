struct Element { int a,b,c; };
struct Array { unsigned size; int unk4,unk8; Element** pages; __forceinline Element& At(unsigned i) { return pages[i >> 8][i & 255]; } };
struct Range { int start, end; };
static __forceinline Element& At(Array* a, unsigned i) { return a->At(i); }
static __forceinline void Swap(Element& a, Element& b) { Element t = a; a = b; b = t; }
// Sorts a paged array using the supplied comparator.
// FUNCTION: 0x009E2840
void FUN_009E2840(Array* a, bool (__cdecl *less)(const Element*, const Element*), int end) {
    if (!end) end = a->size;
    if (end < 2) return;
    Range stack[40];
    Range* top = stack;
    int start = 0;
    for (;;) {
        int i = start;
        if (end-i > 9) {
            int mid = (end-i)/2 + i;
            Swap(At(a,i), At(a,mid));
            ++i;
            int hi = end-1;
            if (less(&At(a,hi), &At(a,i))) Swap(At(a,hi), At(a,i));
            if (less(&At(a,start), &At(a,i))) Swap(At(a,start), At(a,i));
            if (less(&At(a,hi), &At(a,start))) Swap(At(a,hi), At(a,start));
            for (;;) {
                do { ++i; } while (less(&At(a,i), &At(a,start)));
                do { --hi; } while (less(&At(a,start), &At(a,hi)));
                if (i > hi) break;
                Swap(At(a,i), At(a,hi));
            }
            Swap(At(a,start), At(a,hi));
            if (hi-start > end-i) {
                top->start = start; top->end = hi; start = i;
            } else {
                top->start = i; top->end = end; end = hi;
            }
            ++top;
            continue;
        }
        int j = start;
        for (++i; i < end; j = i, ++i) {
            while (less(&At(a,j+1), &At(a,j))) {
                Swap(At(a,j+1), At(a,j));
                if (j == start) break;
                --j;
            }
        }
        if (top <= stack) break;
        --top; start = top->start; end = top->end;
    }
}
