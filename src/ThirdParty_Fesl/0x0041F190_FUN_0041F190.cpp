struct Object {
    int pad[8];
    int unk20;
    int unk24;
    int unk28;
    void FUN_0041F190(int a, int b, int c);
};

// FUNCTION: 0x0041F190
void Object::FUN_0041F190(int a, int b, int c) {
    unk20 = b;
    unk24 = c;
    unk28 = a;
}
