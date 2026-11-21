namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxFaceGraphNode { public: virtual void vf0(); FxFaceGraphNode(); };
class FxCombinerNode : public FxFaceGraphNode {
public:
    static __forceinline void* operator new(unsigned int n, int) { return FxAlloc(n); }
    static void operator delete(void*, int);
    int data[16];
    FxCombinerNode() {}
    virtual void* GetName(); virtual ~FxCombinerNode(); virtual void* Clone(); virtual void* InitType();
    static FxCombinerNode* Create();
};

// Allocates and constructs a combiner node.
// FUNCTION: 0x00A152C0
FxCombinerNode* FxCombinerNode::Create() { return new (0) FxCombinerNode(); }
} }





