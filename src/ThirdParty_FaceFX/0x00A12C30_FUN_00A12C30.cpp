class FaceFXRefPtr {
public:
    FaceFXRefPtr(const FaceFXRefPtr& other);
    virtual ~FaceFXRefPtr();
    int unk[1];
};

namespace OC3Ent { namespace Face {
class FxObject {
public:
    FxObject();
    virtual ~FxObject();
};

class FxNamedObject : public FxObject {
public:
    FxNamedObject(const FaceFXRefPtr& value);
    virtual ~FxNamedObject();
    FaceFXRefPtr name;
};
}}

// FUNCTION: 0x00A12C30
OC3Ent::Face::FxNamedObject::FxNamedObject(const FaceFXRefPtr& value) : name(value)
{
}
