#include <windows.h>

namespace std {
template<class T> class vector {
public:
    vector(unsigned n);
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[3];
};
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

extern int DAT_00b57f90;
extern int DAT_00b57fa0;
extern void* DAT_00bf9384;   // GraphicsStructures::PHYToXMLBuilder::PHYToXMLBuilder::s_PHY

namespace GraphicsStructures {
class PHYBuilder { public: virtual ~PHYBuilder() {} };
class PHYToXMLBuilder : public PHYBuilder {
public:
    PHYToXMLBuilder();
    virtual ~PHYToXMLBuilder();
    bool CreateElement(void* document, void* parent, void* name, void** outElement);
    void PushNode(void* element);
    void* obj4;
    std::vector<unsigned int> nodes8;
    int unk14;
    int unk18;
    int unk1C;
    std::wstring str20;
};
}

// FUNCTION: 0x005AEA10
GraphicsStructures::PHYToXMLBuilder::PHYToXMLBuilder()
    : nodes8(0), unk18(-1), unk1C(-1)
{
    CoCreateInstance(*(const IID*)&DAT_00b57f90, 0, 0x17, *(const IID*)&DAT_00b57fa0, (void**)&obj4);
    void* out;
    CreateElement(obj4, 0, DAT_00bf9384, &out);
    void* element = out;
    PushNode(element);
    typedef void (__stdcall *Fn)(void*);
    Fn fn = (Fn)(*(void***)element)[2];
    fn(element);
}

