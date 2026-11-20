namespace OC3Ent { namespace Face {
class FxName {
    int unk0;
public:
    ~FxName();
};
}}

class FxNameOwner : public OC3Ent::Face::FxName {
public:
    OC3Ent::Face::FxName member;
    ~FxNameOwner();
};

// Forwards destruction to its FxName member and base.
// FUNCTION: 0x00A0B930
FxNameOwner::~FxNameOwner()
{
}
