struct Point {
    float x, y;
};

struct FUN_009CC770_this {
    float x, y, result;

    __forceinline FUN_009CC770_this(float a, float b)
        : x(a), y(b), result(0.0f) {}

    int FUN_009CC770(float* point);
};

__forceinline bool Compare(FUN_009CC770_this* a, FUN_009CC770_this* b) {
    return (unsigned char)a->FUN_009CC770(&b->x) != 0;
}

struct PageTable {
    unsigned count, capacity, unk8;
    FUN_009CC770_this** pages;
    unsigned unk10;
    char flag;

    __forceinline FUN_009CC770_this& At(unsigned i) {
        return pages[i >> 6][i & 63];
    }

    void FUN_009EDA30(unsigned index);
    void FUN_009CC7E0(bool flag);
};

struct InputPages {
    char pad0[20];
    Point** pages;
};

struct Input {
    InputPages* table;
    unsigned count, start;
};

struct FUN_009CDD70_this {
    char pad0[24];
    PageTable table;

    void FUN_009CD990(float*, bool);
    void FUN_009CDD70(Input*, float*, bool);
};

// Copies points into the page table, removes zero-length segments, and processes the path.
// FUNCTION: 0x009CDD70
void FUN_009CDD70_this::FUN_009CDD70(Input* input, float* arg, bool flag) {
    PageTable* t = &table;
    t->count = 0;
    t->flag = 0;
    for (unsigned i = 0; i < input->count; ++i) {
        unsigned n = input->start + i;
        Point* src = &input->table->pages[n >> 8][n & 255];
        FUN_009CC770_this p(src->x, src->y);
        if (t->count > 1 &&
            !Compare(&t->At(t->count - 2), &t->At(t->count - 1)) &&
            t->count) {
            --t->count;
        }
        unsigned page = t->count >> 6;
        if (page >= t->capacity)
            t->FUN_009EDA30(page);
        FUN_009CC770_this* e = &t->pages[page][t->count & 63];
        *e = p;
        ++t->count;
    }
    t->FUN_009CC7E0(!flag);
    FUN_009CD990(arg, flag);
}
