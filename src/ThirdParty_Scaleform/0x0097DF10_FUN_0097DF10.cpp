__forceinline unsigned Scan(int* p) {
    unsigned limit=p[1], n=0;
    int* q=p+2;
    do { if (*q != -2) break; ++n; q+=8; } while(n<=limit);
    return n;
}
struct FUN_0097DF10 { int* items; int* Function(int* out); };
// Finds the first occupied 32-byte entry and returns its owner and index.
// FUNCTION: 0x0097DF10
int* FUN_0097DF10::Function(int* out) {
    int* p = items;
    FUN_0097DF10* owner;
    unsigned n;
    if (!p) { owner=0; n=0; }
    else {
        n=Scan(p);
        owner=this;
    }
    out[1]=n; out[0]=(int)owner; return out;
}
