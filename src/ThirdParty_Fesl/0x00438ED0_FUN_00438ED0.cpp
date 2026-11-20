struct FeslAlloc {
    void FUN_0041CEC0(void *p, int n);
};

struct Elem {
    char *begin;
    int pad4;
    char *cap;
    FeslAlloc a0;
    char *begin2;
    int pad14;
    char *cap2;
    FeslAlloc a1;
};

// Destroys a range of 32-byte elements, freeing their two buffers.
// FUNCTION: 0x00438ED0
void __stdcall FUN_00438ED0(Elem *first, Elem *last)
{
    for (; first < last; ++first) {
        char *p = first->begin2;
        int n = first->cap2 - p;
        if (n > 1 && p)
            first->a1.FUN_0041CEC0(p, n);
        p = first->begin;
        n = first->cap - p;
        if (n > 1 && p)
            first->a0.FUN_0041CEC0(p, n);
    }
}
