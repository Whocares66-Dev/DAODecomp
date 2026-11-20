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

void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures {
struct NodeVec { unsigned f0, f4, f8; };
class PHYToXMLBuilder {
public:
    char pad0[8];
    NodeVec nodes8; //
    //
    //
    char pad14[0xc];
    ECBase::ECString str20;
    bool SetAttribute(void* element, void* name, void* value);
    void SetRevoluteLimits(float* a, float* b);
};
}

// FUNCTION: 0x005AE430
void GraphicsStructures::PHYToXMLBuilder::SetRevoluteLimits(float* a, float* b)
{
    static void* s_Limit = (void*)L"Limit";
    __declspec(align(64)) struct Aligned { void* s; void** end; } args;
    ECBase::ECString* str = &str20;
    ECBase::ECString::Format(str, (unsigned short*)L"%f %f %f %f %f %f",
        (double)a[0], (double)a[1], (double)a[2], (double)b[0], (double)b[1], (double)b[2]);
    void* volatile s;
    if (str->capacity18 >= 8) s = str->data4; else s = &str->data4;
    unsigned last = nodes8.f8;
    NodeVec* vec = &nodes8;
    if (vec->f4 > last) _invalid_parameter_noinfo();
    NodeVec* v = vec;
    struct { unsigned a; unsigned b; } volatile tmp;
    tmp.b = last;
    if (last <= vec->f4) _invalid_parameter_noinfo();
    vec = (NodeVec*)(last - 4);
    if (!((unsigned)vec < v->f8)) _invalid_parameter_noinfo();
    SetAttribute(*(void**)vec, s_Limit, s);
}




