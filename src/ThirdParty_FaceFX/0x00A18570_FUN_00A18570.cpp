namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);

class FxFaceGraphNode {
public:
    FxFaceGraphNode();
    virtual void* GetType();
    int unk08[15];
};

class FxCurrentTimeNode : public FxFaceGraphNode {
public:
    FxCurrentTimeNode() : FxFaceGraphNode() {}
    void* operator new(unsigned int size) { return FxAlloc(size); }
    int unk40;
    virtual void* GetName();
    static FxCurrentTimeNode* Create();
};
}}

namespace OC3Ent { namespace Face {
// FUNCTION: 0x00A18570
FxCurrentTimeNode* FxCurrentTimeNode::Create()
{
    return new FxCurrentTimeNode();
}
}}
