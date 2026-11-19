struct LodMapTraits {};

struct LodEntry {
    unsigned int id;
    unsigned int count;
    unsigned int weightBits;
    float cost;
};

namespace std {
template<class K, class V>
class map {
public:
    V* at(K* key);
};

template<class T>
class _Tree {
public:
    unsigned int erase(unsigned int* key);
};
}

class Target {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48(int v);
};

class ObjPart {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual Target* vf60();
};

class CObj {
public:
    char pad0[0x70];
    ObjPart part;
};

class CClientExoApp {
public:
    CObj* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class LodBand {
public:
    float f0;
    float f4;
    float f8;
    float fC;
    float f10;
    int unk14;
    int unk18;
    std::_Tree<LodMapTraits> tree;
    void RemoveObject(unsigned int id, unsigned char notify);
};

// FUNCTION: 0x006182F0
void LodBand::RemoveObject(unsigned int id, unsigned char notify)
{
    double t = f10;
    f10 = (float)(t - (double)reinterpret_cast<std::map<unsigned int, LodEntry>*>(&tree)->at(&id)->cost);
    tree.erase(&id);
    if (notify != 0) {
        CObj* obj = g_clientExoApp->GetObjectById(id);
        if (obj != 0) {
            Target* t2 = obj->part.vf60();
            if (t2 != 0) {
                t2->vf48(unk18);
            }
        }
    }
}
