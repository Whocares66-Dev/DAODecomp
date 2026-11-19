// Candidate for 0x005ACEF0 GraphicsStructures::PHYToXMLBuilder::FormatVec3. Check: python tools/daocheck.py <this file>

namespace ECBase {
class ECString {
public:
    int unk0;
    void* data4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned capacity18;
    static void __cdecl Format(void* dest, unsigned short* format, ...);
};
}

namespace GraphicsStructures {
class PHYToXMLBuilder {
public:
    char pad0[0x18];
    int unk18;
    int pad1C;
    ECBase::ECString str20;
    void* FormatVec3(void* v);
};
}

// FUNCTION: 0x005ACEF0
void* GraphicsStructures::PHYToXMLBuilder::FormatVec3(void* v)
{
    ECBase::ECString* s = &str20;
    float* p = (float*)v;
    ECBase::ECString::Format(s, (unsigned short*)L"%f %f %f", (double)p[0], (double)p[1], (double)p[2]);
    if (s->capacity18 >= 8) {
        return s->data4;
    }
    return &s->data4;
}
