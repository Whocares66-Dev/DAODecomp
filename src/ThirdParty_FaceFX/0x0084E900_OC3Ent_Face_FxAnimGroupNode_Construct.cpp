namespace OC3Ent { namespace Face {
class FxAnimGroup {
public:
    FxAnimGroup();
    char pad[0x14];
};
class FxAnimGroupNode {
public:
    FxAnimGroup group;
    int unk14, unk18;
    FxAnimGroupNode() : unk14(0), unk18(0) {}
    static void __cdecl Construct(void* node);
};
}}
inline void* operator new(unsigned, void* p) { return p; }
inline void operator delete(void*, void*) {}
// FUNCTION: 0x0084E900
void __cdecl OC3Ent::Face::FxAnimGroupNode::Construct(void* node)
{
    new (node) FxAnimGroupNode();
}
