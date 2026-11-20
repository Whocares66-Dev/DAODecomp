struct Filter {
    unsigned char state;
    unsigned int mask;
    unsigned int FUN_00983C00(int* p);
    void FUN_00983360();
    // Combines two filters' results over the same argument.
    void FUN_0092FB50(int* p, Filter* other);
};

// FUNCTION: 0x0092FB50
void Filter::FUN_0092FB50(int* p, Filter* other) {
    unsigned int c = other->FUN_00983C00(p) & FUN_00983C00(p);
    if (state >= 5)
        FUN_00983360();
    mask = c;
    state = 4;
}
