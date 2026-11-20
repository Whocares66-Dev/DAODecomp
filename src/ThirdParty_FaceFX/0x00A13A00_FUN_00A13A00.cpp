namespace OC3Ent { namespace Face {
void FxFree(void*, int);
class FxObject { public: virtual ~FxObject(); };
class FxNamedObject : public FxObject { public: int pad[4]; virtual ~FxNamedObject(); };
} }
struct Entry { void* data; int size; int capacity; };
void FUN_00A133A0(Entry*, Entry*);
struct Entries {
    Entry* data; int size; int count;
    ~Entries() { FUN_00A133A0(data, data + count); OC3Ent::Face::FxFree(data, size * 12); data = 0; count = 0; size = 0; }
};
namespace OC3Ent { namespace Face {
class FxFaceGraphNodeUserProperty : public FxNamedObject {
public: Entries entries; virtual ~FxFaceGraphNodeUserProperty();
};
} }
// Destroys the property entries and its named-object base.
// FUNCTION: 0x00A13A00
OC3Ent::Face::FxFaceGraphNodeUserProperty::~FxFaceGraphNodeUserProperty() {}
