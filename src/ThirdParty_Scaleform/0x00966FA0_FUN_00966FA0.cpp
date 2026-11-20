struct Object {
    bool FUN_0092B830(int value);
    char pad[0xAB4];
    unsigned char unkAB4;
    int FUN_00966FA0(int value);
};

// FUNCTION: 0x00966FA0
int Object::FUN_00966FA0(int value) {
    if (FUN_0092B830(value) && unkAB4) return 1;
    return 0;
}
