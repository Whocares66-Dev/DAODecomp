struct Pair { int* first; int* last; };
struct Container {
    int* unk0;
    int* end;
    int* capacity;
    Pair* Make(Pair* __restrict out);
};
void __cdecl _invalid_parameter_noinfo();
// FUNCTION: 0x004D5CA0
Pair* Container::Make(Pair* __restrict out) {
    int* cap = capacity;
    int* finish = end;
    out->first = 0;
    if (end > cap) _invalid_parameter_noinfo();
    out->first = (int*)this;
    out->last = cap;
    return out;
}
