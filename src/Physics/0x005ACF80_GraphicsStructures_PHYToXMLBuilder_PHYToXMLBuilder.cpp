namespace std {
template <class T>
class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int unk[6];
};
class wstring {
public:
    ~wstring();
};
}

namespace GraphicsStructures {
class PHYBuilder {
public:
    virtual ~PHYBuilder() {}
};

struct PHYObj;
struct PHYObjVtbl {
    void* slot0;
    void* slot1;
    void (__stdcall *slot2)(PHYObj* self);
};
struct PHYObj {
    PHYObjVtbl* vt;
};

class PHYToXMLBuilder : public PHYBuilder {
public:
    virtual ~PHYToXMLBuilder();
    PHYObj* obj4;
    std::vector<void*> nodes8;
    std::wstring str20;
};
}

// FUNCTION: 0x005ACF80
GraphicsStructures::PHYToXMLBuilder::~PHYToXMLBuilder()
{
    obj4->vt->slot2(obj4);
    obj4 = 0;
}
