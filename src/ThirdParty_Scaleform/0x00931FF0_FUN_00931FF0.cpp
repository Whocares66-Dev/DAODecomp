struct MemberVisitor {
    virtual ~MemberVisitor();
    int unk4;
    int unk8;
    unsigned char unkC;
    unsigned char unkD;
    MemberVisitor(int a, int b, unsigned char c, unsigned char d);
};

// FUNCTION: 0x00931FF0
MemberVisitor::MemberVisitor(int a, int b, unsigned char c, unsigned char d)
    : unk4(b), unk8(a), unkC(c), unkD(d) {}
