#include <windows.h>

namespace Umbra {
class Object {
public:
    enum Property { PROPERTY0 = 0 };
    void set(Property p, bool enable);
};
}

namespace std {
template <class A, class B>
struct pair {
    pair();
    int pad[3];
};
}

class Holder {
public:
    Umbra::Object* obj;
    int pad[2];
    bool flag;
};

class Elem {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual int unk1C();
    int pad[7];
    Holder* holder;
};

class Base180 {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual bool unk90();
    char pad[0x17C];
};

class Derived : public Base180, public Elem {
};

struct VecIt {
    Elem** p;
    Elem*& operator*() const { return *p; }
    VecIt& operator++() { ++p; return *this; }
    bool operator<(const VecIt& o) const { return p < o.p; }
};

class Core {
public:
    void GetVectorRange(Elem*** outBegin, Elem*** outEnd);
};

class Iface {
public:
    virtual ~Iface();
    virtual Core* unk04();
};

struct Node {
    int pad0;
    Iface iface;
};

class Stub {
public:
    Stub* GetAddress_0x90();
    Node** ListFrontOrDefault(std::pair<int, bool>* p);
};

namespace ECBase {
class ECList {
public:
    Node** GetNext_0xC(std::pair<int, bool>* it);
};
}

namespace Renderer {
class EclipseUmbraScene {
public:
    virtual ~EclipseUmbraScene();
    virtual void SetMeshObjectsUmbraProperty0(bool value);
    int pad0[3];
    Stub* unk10;
};
}

// FUNCTION: 0x004671F0
void Renderer::EclipseUmbraScene::SetMeshObjectsUmbraProperty0(bool value)
{
    Stub* list = unk10->GetAddress_0x90();
    std::pair<int, bool> pos;
    for (Node* node = *list->ListFrontOrDefault(&pos); node != 0;
         node = *((ECBase::ECList*)list)->GetNext_0xC(&pos)) {
        Elem** begin;
        Elem** end;
        Core* core = node->iface.unk04();
        core->GetVectorRange(&begin, &end);
        Elem** it;
        Elem** last;
        it = *(Elem** volatile*)&begin;
        last = *(Elem** volatile*)&end;
        if (it < last) {
            do {
                if ((*it)->unk1C() == 1) {
                    Base180* b = *it ? (Base180*)((char*)*(Elem* volatile*)it - 0x180) : 0;
                    if (b->unk90()) {
                        Holder* h = (*it)->holder;
                        if (h != 0 && h->flag) {
                            h->obj->set(Umbra::Object::PROPERTY0, value);
                        }
                    }
                }
            } while (++it < last);
            begin = it;
        }
    }
}




