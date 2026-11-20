namespace OC3Ent { namespace Face {
class FxClass;
class FxFaceGraphNode {
public:
    virtual FxClass* GetClass();
    void vfunction6(FxFaceGraphNode*);
    char pad4[0x40];
};
class FxBonePoseNode : public FxFaceGraphNode {
public:
    void FUN_00A151C0(FxBonePoseNode*);
};
}}
class FaceFXNode { public: bool contains(OC3Ent::Face::FxClass*); };
class FaceFXTriple { public: FaceFXTriple& operator=(void*); };
extern OC3Ent::Face::FxClass* DAT_00C4BDB8;
OC3Ent::Face::FxClass* FUN_00A150F0();
// Copies the base node and, for a compatible node, its pose data.
// FUNCTION: 0x00A151C0
void OC3Ent::Face::FxBonePoseNode::FUN_00A151C0(FxBonePoseNode* node) {
    if (node) {
        FxFaceGraphNode::vfunction6(node);
        if (!DAT_00C4BDB8) DAT_00C4BDB8 = FUN_00A150F0();
        FxClass* cls = DAT_00C4BDB8;
        FaceFXNode* type = (FaceFXNode*)node->GetClass();
        if (type && type->contains(cls))
            *(FaceFXTriple*)((char*)node + 0x44) = (char*)this + 0x44;
    }
}
