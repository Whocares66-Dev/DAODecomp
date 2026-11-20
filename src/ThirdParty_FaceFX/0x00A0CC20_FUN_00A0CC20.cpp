namespace OC3Ent { namespace Face {
class FxObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
};
class FxNamedObject : public FxObject {
public:
    int unk4;
    FxNamedObject();
    virtual ~FxNamedObject();
};
template<class T> class FxArray {
public:
    T* data;
    unsigned size;
    unsigned capacity;
    FxArray();
    ~FxArray();
};
class FxAnimGroup : public FxNamedObject {
public:
    FxArray<int> unk8;
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual ~FxAnimGroup();
};
}}

// FUNCTION: 0x00A0CC20
OC3Ent::Face::FxAnimGroup::~FxAnimGroup()
{
}
