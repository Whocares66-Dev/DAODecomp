// Calls the base vfunction7, then (if the node has a range) sets its two float offsets from hi - lo.
struct FxRange {
    int pad0[4];
    float lo;      // +0x10
    float hi;      // +0x14
};
struct FxEntry {
    int pad0[3];
    FxRange* range;   // +0x0c
};
struct FxFaceGraphNode {
    int pad0[7];
    FxEntry* entry;   // +0x1c
    int unk20;
    int unk24;
    bool vfunction7(int value);
};
struct FxDeltaNode : FxFaceGraphNode {
    void FUN_00A13E40(float value);   // 0x00A13E40: writes +0x10
    void FUN_00A13E50(float value);   // 0x00A13E50: writes +0x14
    bool vfunction7(int value);
};

// FUNCTION: 0x00A17B60
bool FxDeltaNode::vfunction7(int param_1) {
    if (unk24 == 0) {
        FxFaceGraphNode::vfunction7(param_1);
        FxRange* r = entry->range;
        if (r != 0) {
            float d = r->hi - r->lo;
            FUN_00A13E50(d);
            FUN_00A13E40(-d);
        }
        return true;
    }
    return false;
}
