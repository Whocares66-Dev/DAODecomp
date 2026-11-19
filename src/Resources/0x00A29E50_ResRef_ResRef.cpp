class ResRef {
public:
    int pad0[8];          // +0x00..+0x1F
    unsigned char unk20;  // +0x20
    ResRef();
};

// FUNCTION: 0x00A29E50
ResRef::ResRef()
{
    int* p = (int*)((char*)this + 0x21);
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
}
