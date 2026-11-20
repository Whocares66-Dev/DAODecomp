namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);

class FxFaceGraphNode {
public:
    FxFaceGraphNode();
    virtual ~FxFaceGraphNode();
};

class FxDeltaNode : public FxFaceGraphNode {
public:
    int pad[16];
    FxDeltaNode() {}
    static void* operator new(unsigned int size) { return FxAlloc(size); }
    static FxDeltaNode* Create();
};
}}

// FUNCTION: 0x00A17A40
OC3Ent::Face::FxDeltaNode* OC3Ent::Face::FxDeltaNode::Create()
{
    return new FxDeltaNode();
}
