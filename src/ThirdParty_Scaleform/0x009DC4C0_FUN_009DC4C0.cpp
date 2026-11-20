struct Receiver {
    void FUN_009DC410(void* a, void* b, void* c);
    Receiver* FUN_009DC4C0(Receiver* p, void* a, void* b);
};
// FUNCTION: 0x009DC4C0
Receiver* Receiver::FUN_009DC4C0(Receiver* p, void* a, void* b) {
    p->FUN_009DC410(this, a, b);
    return p;
}
