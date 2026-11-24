#include "GraphicsStructures/VertexElement.h"  // verified class header (tools/adopt.py)
#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
namespace std {

template<class T> class vector {
public:
    int pad[4];
    vector(unsigned int count);
    void push_back(const T& v);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

void* operator_new(unsigned int size);

class SubmitDriver {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void* unk21(void* p, unsigned int size, int a, int b, int c, int d);
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void* unk26(void* a, unsigned int b, unsigned int c, unsigned int d, unsigned int e, void* f, unsigned int g);
};

namespace GraphicsStructures {
class FontGlyphBatch {
public:
    std::wstring name;
    int unk1C;
    void* unk20;
    void* unk24;
    void* unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int pad1[(0x838 - 0x40) / 4];
    unsigned int unk838;
    int unk83c;
    int unk840;
    SubmitDriver* unk844;
    int unk848;

    FontGlyphBatch(const std::wstring* name, void* driver, int a, int b, int c);
};
}

struct BatchEntry {
    void* buffer;
    int zero1;
    int zero2;
    int size;
};

// FUNCTION: 0x0055D090
GraphicsStructures::FontGlyphBatch::FontGlyphBatch(const std::wstring* name, void* driver, int a, int b, int c)
    : name(*name)
{
    unk844 = (SubmitDriver*)driver;
    unk83c = a;
    unk840 = b;
    unk1C = c;
    unk838 = 0;
    void* buf = operator_new(0xc0000);
    unk34 = 0x200;
    unk30 = 0x200;
    unk20 = buf;
    unk24 = 0;
    unk28 = 0;
    unk2c = 0;
    unk848 = 0x14;
    unk24 = unk844->unk21(buf, 0xc0000, 3, 1, 0, 0);
    std::vector<BatchEntry> vec(0);
    BatchEntry e;
    e.buffer = unk24;
    e.zero1 = 0;
    e.zero2 = 0;
    e.size = 0x20;
    vec.push_back(e);
    VertexElement elems[4];
    elems[3].stream = -1;
    elems[0].stream = 0;
    elems[0].unk4 = 0;
    elems[0].unk8 = 3;
    elems[0].usage = 9;
    elems[0].usageIndex = 0;
    elems[0].unk14 = 0;
    elems[1].stream = 0;
    elems[1].unk4 = 0x10;
    elems[1].unk8 = 4;
    elems[1].usage = 0xa;
    elems[1].usageIndex = 0;
    elems[1].unk14 = 0;
    elems[2].stream = 0;
    elems[2].unk4 = 0x14;
    elems[2].unk8 = 1;
    elems[2].usage = 5;
    elems[2].usageIndex = 0;
    elems[2].unk14 = 0;
    unk28 = unk844->unk26(&vec, 0x6000, 0, 0, 0, elems, 0);
}
