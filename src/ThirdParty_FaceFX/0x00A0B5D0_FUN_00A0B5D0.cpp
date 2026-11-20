namespace OC3Ent { namespace Face {
class FxName { public: ~FxName(); int unk0; };
class FxNamedObject { public: virtual ~FxNamedObject(); int unk4; };
class FxAnimGroup { public: int pad[3]; virtual ~FxAnimGroup(); };
class FxAnimSet : public FxNamedObject {
public:
    FxName name;
    FxAnimGroup group;
    virtual ~FxAnimSet();
};
}}

// FUNCTION: 0x00A0B5D0
OC3Ent::Face::FxAnimSet::~FxAnimSet() {}
