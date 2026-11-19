// Candidate for 0x00A29F40 ResRef::ToCString. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct ResRefBlock32 {
    int w[8];
};

class ResRef {
public:
    int pad0[8];          // +0x00..+0x1F
    unsigned char unk20;  // +0x20
    char* ToCString();
};

// FUNCTION: 0x00A29F40
char* ResRef::ToCString()
{
    *(ResRefBlock32*)this = *(ResRefBlock32*)((char*)this + 0x21);
    unk20 = 0;
    return (char*)this;
}
