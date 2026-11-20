struct Entry {
    int pad[10];
    void FUN_009CEDB0(const void*);
};
struct Container {
    Entry* data;
    int count;
    void FUN_009478A0(int);
    void FUN_0095D1C0(const void* source);
};
// FUNCTION: 0x0095D1C0
void Container::FUN_0095D1C0(const void* source) {
    int count = this->count + 1;
    FUN_009478A0(count);
    data[count - 1].FUN_009CEDB0(source);
}
