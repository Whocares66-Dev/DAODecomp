namespace OC3Ent {
namespace Face {
class FxName {
public:
    ~FxName();
};
class FxObject {
public:
    virtual ~FxObject();
};
class FxNamedObject : public FxObject {
public:
    FxName name;
    virtual ~FxNamedObject();
};
}
}

// FUNCTION: 0x00A12C90
OC3Ent::Face::FxNamedObject::~FxNamedObject()
{
}
