namespace OC3Ent { namespace Face {
class FxNamedObject {
public:
    FxNamedObject(const FxNamedObject& other);
    virtual ~FxNamedObject();
    int unk4;
};
class FxObject {
public:
    FxObject(const FxObject& other);
};
class FxAnimGroup : public FxNamedObject {
public:
    FxObject FxObject_data;
    FxAnimGroup(const FxAnimGroup& other);
};
}}
// FUNCTION: 0x00A0D910
OC3Ent::Face::FxAnimGroup::FxAnimGroup(const FxAnimGroup& other)
    : FxNamedObject(other), FxObject_data(other.FxObject_data)
{
}
