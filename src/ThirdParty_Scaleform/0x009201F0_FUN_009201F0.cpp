struct RCNode;
struct RCFunctions {
    void (__fastcall *addRef)(RCNode*);
    void (__fastcall *release)(RCNode*, int);
};
struct RCNode { int unk0; int unk4; RCFunctions* unk8; };
struct RCPtr {
    void* p;
    RCNode* unk4;
    void Assign(const RCPtr& other);
    RCPtr& FUN_009201F0(const RCPtr& other);
};
// Assigns both the reference-counted pointer and its associated node.
// FUNCTION: 0x009201F0
RCPtr& RCPtr::FUN_009201F0(const RCPtr& other)
{
    Assign(other);
    RCNode* node = other.unk4;
    if (node) node->unk8->addRef(node);
    if (unk4) unk4->unk8->release(unk4, 0);
    unk4 = other.unk4;
    return *this;
}

