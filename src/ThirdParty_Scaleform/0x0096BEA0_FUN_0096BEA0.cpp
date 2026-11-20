// Copies the 8-byte entry idx of the array at +0x20 into *out and returns out.
struct Entry8 { int first; int second; };

class ArrayHolder {
public:
    int pad0[8];          // +0x00..+0x1F
    Entry8* entries;      // +0x20
    Entry8* GetEntry(Entry8* out, int idx) const;
};

// FUNCTION: 0x0096BEA0
Entry8* ArrayHolder::GetEntry(Entry8* __restrict out, int idx) const {
    Entry8* e = entries + idx;
    out->first = e->first;
    out->second = e->second;
    return out;
}
