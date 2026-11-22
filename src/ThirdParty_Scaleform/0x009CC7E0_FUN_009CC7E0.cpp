#include <math.h>

struct FUN_009CC770_this {
    float x, y, result;
    bool FUN_009CC770(float* point);
};
struct PageTable {
    unsigned int count, capacity, unk8;
    FUN_009CC770_this** pages;
    unsigned int unk10;
    bool closed;
    void FUN_009EDA30(unsigned int index);
    void FUN_009CC7E0(bool close);
    __forceinline FUN_009CC770_this& at(unsigned int i) { return pages[i >> 6][i & 63]; }
    __forceinline void pop() { if (count) --count; }
    __forceinline void push(const FUN_009CC770_this& p) {
        unsigned int i = count >> 6;
        if (i >= capacity) FUN_009EDA30(i);
        pages[i][count & 63] = p;
        ++count;
    }
};
// Removes coincident points and computes segment lengths, optionally closing the path.
// FUNCTION: 0x009CC7E0
void PageTable::FUN_009CC7E0(bool close) {
    closed = false;
    if (close && count) {
        FUN_009CC770_this* first = &at(0);
        if (count > 1 && !at(count-2).FUN_009CC770(&at(count-1).x)) pop();
        push(*first);
    }
    if (count > 1) {
        closed = !at(count-1).FUN_009CC770(&at(0).x);
        while (count > 1) {
            FUN_009CC770_this& last = at(count-1);
            FUN_009CC770_this& prev = at(count-2);
            float dx = last.x - prev.x;
            float dy = last.y - prev.y;
            double dot; for(unsigned i=0;i<2;++i) { double v = i==0 ? dy : dx; if(i==0) dot=v*v; else dot += v*v; } float len=sqrtf((float)dot);
            prev.result = len;
            if (len > 9.999999747378752e-05) break;
            FUN_009CC770_this tmp = at(count-1);
            pop(); pop(); push(tmp);
        }
    }
    if (closed) {
        while (count > 2) {
            FUN_009CC770_this& first = at(0);
            FUN_009CC770_this& last = at(count-1);
            float dx = first.x - last.x;
            float dy = first.y - last.y;
            double dot; for(unsigned i=0;i<2;++i) { double v = i==0 ? dy : dx; if(i==0) dot=v*v; else dot += v*v; } float len=sqrtf((float)dot);
            last.result = len;
            if (len > 9.999999747378752e-05) break;
            pop();
        }
        if (count < 3) closed = false;
    }
}
