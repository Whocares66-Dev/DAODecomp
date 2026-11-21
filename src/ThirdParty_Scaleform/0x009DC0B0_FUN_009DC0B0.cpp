struct FUN_009DC060_Data {
    unsigned unk0, unk4, unk8;
    union { unsigned char unkC; struct { unsigned char kind : 3; }; };
    FUN_009DC060_Data() : unkC(0) {}
    __forceinline FUN_009DC060_Data& operator=(const FUN_009DC060_Data& s) {
        unk0 = s.unk0;
        unk4 = s.unk4;
        unk8 = s.unk8;
        unkC = s.unkC;
        return *this;
    }
    void FUN_009DC060(const FUN_009DC060_Data* src);
};
struct Entry {
    unsigned unk0, unk4, unk8, start, len, unk14;
    FUN_009DC060_Data data;
    Entry() : unk0(-1), unk4(0), unk8(-1), start(0), len(0), unk14(0) {}
    __forceinline Entry& operator=(const Entry& s) {
        unk0 = s.unk0;
        unk4 = s.unk4;
        unk8 = s.unk8;
        start = s.start;
        len = s.len;
        unk14 = s.unk14;
        data = s.data;
        return *this;
    }
};
struct List {
    Entry* entries;
    unsigned count;
};
struct Context {
    List* list;
    unsigned pos;
    int unk8;
    Entry result;
    unsigned mask;
    void FUN_009DC0B0();
};
// Selects the next matching range and combines its data with overlapping ranges.
// FUNCTION: 0x009DC0B0
void Context::FUN_009DC0B0() {
    Entry result;
    unsigned end;
    do {
        end = -1;
        for (unsigned i = 0, count = list->count; i < count; ++i) {
            const Entry* __restrict e = &list->entries[i];
            unsigned mask = e->data.unkC & this->mask;
            if (mask) {
                unsigned pos = this->pos;
                if (e->len > 0 && pos >= e->start && pos < e->start + e->len) {
                    if (!result.unk4) {
                        result = *e;
                        result.len -= pos - result.start;
                        result.start = this->pos;
                        if (result.start + result.len > end) {
                            result.len = end - result.start;
                            end = result.len + result.start;
                        }
                    } else if ((e->data.unkC & this->mask) != this->mask) {
                        result.data.FUN_009DC060(&e->data);
                        unsigned limit = e->start + e->len;
                        if (limit >= result.start + result.len) limit = result.start + result.len;
                        result.len = limit - result.start;
                        end = result.len + result.start;
                    }
                }
                if (e->start > this->pos) {
                    if (end >= e->start) end = e->start;
                    if (result.unk4 && result.start + result.len > end) result.len = end - result.start;
                }
            }
        }
        this->result = result;
        this->pos = end;
    } while (!result.unk4 && end != -1);
}
