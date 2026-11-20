struct MemberVisitor {
    virtual void Visit();
    void* unk4;
    void* unk8;
    MemberVisitor(void*, void*);
};

// Initializes a visitor and invokes the supplied object's callback when present.
// FUNCTION: 0x00933270
MemberVisitor::MemberVisitor(void* a, void* b) {
    if (b) {
        void** table = *(void***)((char*)b + 8);
        ((void (__thiscall *)(void*))table[0])(b);
    }
    unk4 = b;
    unk8 = a;
}
