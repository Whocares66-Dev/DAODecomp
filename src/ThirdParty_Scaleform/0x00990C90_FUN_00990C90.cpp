struct Target {
    void Call(unsigned value, int a, int b, int* c);
};
struct ScaleformIter {
    Target* target;
    int unk4;
    int index;
    void Next(int a, int b, int* c);
};
// FUNCTION: 0x00990C90
void ScaleformIter::Next(int a, int b, int* c) {
    unsigned value = (unsigned)index;
    if ((int)value < 0 || value == 0xffffffffu)
        value = *(unsigned*)((char*)target + 4);
    target->Call(value, a, b, c);
    ++index;
}
