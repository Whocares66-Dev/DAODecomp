struct EntryArray { int** data; unsigned size; };
struct GFxTextDocView {
    int pad0[11];
    EntryArray unk2C;
    char pad34[0x11a];
    unsigned char unk14E;
    void FUN_009910E0(int* arg);
};
struct EntryIterator {
    EntryArray* array;
    int index;
    __forceinline bool IsFinished() const { return !array || (unsigned)index >= array->size || index < 0; }
    __forceinline void Advance() { if ((unsigned)index < array->size) ++index; }
    __forceinline int* Get() const { return array->data[index]; }
};
// Marks matching entries and sets the view's dirty flag.
// FUNCTION: 0x009910E0
void GFxTextDocView::FUN_009910E0(int* arg) {
    EntryIterator it = { &unk2C, 0 };
    bool found = false;
    while (!it.IsFinished()) {
        int* entry = it.Get();
        int key = arg[8];
        bool flag = (unsigned)entry[0] >> 31;
        int value = flag ? entry[1] : entry[7];
        if (key == value) {
            found = true;
            if (flag) entry[2] |= 0xffffff;
            else entry[2] = -1;
        } else if (found) break;
        it.Advance();
    }
    unk14E |= 1;
}
