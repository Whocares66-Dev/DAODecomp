template<class T> struct GArrayDataBase {
    T* data;
    int size;
    void Resize(unsigned int);
};
typedef struct {
    char pad0[0x34];
    GArrayDataBase<int> array;
} ArrayStorage;
// Inserts zero-initialized entries into the array at the requested position.
// FUNCTION: 0x009B69D0
void __fastcall FUN_009B69D0(ArrayStorage* self, void*, int index, int count) {
    int oldSize = self->array.size;
    GArrayDataBase<int>* a = &self->array;
    a->Resize(oldSize + count);
    if (oldSize) {
        for (int i = self->array.size - 1; i >= index + count; --i)
            a->data[i] = a->data[i - count];
    }
    for (int i = 0; i < count; ++i)
        a->data[index + i] = 0;
}


