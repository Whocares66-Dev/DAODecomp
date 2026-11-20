struct GASObject;
struct GASObjectVTable { void (__thiscall *AddRef)(GASObject*); };
struct GASObject { int unk0; int unk4; GASObjectVTable* unk8; };
class MemberVisitor {
public:
    virtual void Visit();
    GASObject* unk4;
    void* unk8;
    MemberVisitor(void*, GASObject*);
};
// Initializes the visitor and retains its object when present.
// FUNCTION: 0x00966DB0
MemberVisitor::MemberVisitor(void* context, GASObject* object) {
    if (object) object->unk8->AddRef(object);
    unk4 = object;
    unk8 = context;
}
