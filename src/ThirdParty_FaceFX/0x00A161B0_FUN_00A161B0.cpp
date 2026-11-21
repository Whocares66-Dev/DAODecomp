namespace OC3Ent { namespace Face {
class FxClass;
class FxFaceGraphNode { public: virtual const FxClass* GetClass() const; };
void FxFree(void*, unsigned);
struct FUN_00A15760_Entry { const FxClass* type; int data[3]; bool FUN_00A15760(FxFaceGraphNode*); };
class FxFaceGraph {
public:
    int unk0; FxFaceGraphNode** nodes; unsigned unk8; unsigned nodeCount; int unk10;
    FUN_00A15760_Entry* entries; unsigned capacity; unsigned count;
    void RegisterNodeType(FxFaceGraphNode*);
    void FUN_00A161B0(bool);
};
} }
void FUN_00A15960(int, int);
namespace OC3Ent { namespace Face {
// Rebuilds the graph's node type groups.
// FUNCTION: 0x00A161B0
void FxFaceGraph::FUN_00A161B0(bool clear) {
    if (clear) {
        FUN_00A15760_Entry* old = *(FUN_00A15760_Entry* volatile*)&entries; *(FUN_00A15760_Entry* volatile*)&entries = 0;
        unsigned oldCapacity = *(volatile unsigned*)&capacity; *(volatile unsigned*)&capacity = 0;
        unsigned oldCount = *(volatile unsigned*)&count; *(volatile unsigned*)&count = 0;
        FUN_00A15960((int)old, (int)(old + oldCount));
        FxFree(old, oldCapacity * 16);
    }
    unsigned n = nodeCount;
    for (unsigned i = 0; i < n; ++i) {
        FxFaceGraphNode* node = nodes[i];
        RegisterNodeType(node);
        const FxClass* type = node->GetClass();
        if (type) {
            unsigned size = count;
            for (unsigned j = 0; j < size; ++j) {
                if (entries[j].type == type) {
                    if (j != (unsigned)-1) entries[j].FUN_00A15760(node);
                    break;
                }
            }
        }
    }
}
} }

