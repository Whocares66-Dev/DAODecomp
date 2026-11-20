struct GLock { void Lock(); void Unlock(); };
struct Pair { unsigned a, b; };
struct FUN_009177E0_this {
    int pad0[0x70 / 4]; int count;
    int pad74[(0xe4 - 0x74) / 4]; GLock lock;
    int padE8[(0xf8 - 0xe8) / 4]; Pair* entries;
    Pair* Get(Pair* __restrict out, int index);
};
// Copies an indexed pair, locking when the count is below two.
// FUNCTION: 0x009177E0
Pair* FUN_009177E0_this::Get(Pair* __restrict out, int index) {
    if (count >= 2) {
        Pair* p = &entries[index];
        out->a = p->a;
        out->b = p->b;
        return out;
    }
    lock.Lock();
    Pair* p = &entries[index];
    out->a = p->a;
    out->b = p->b;
    lock.Unlock();
    return out;
}


