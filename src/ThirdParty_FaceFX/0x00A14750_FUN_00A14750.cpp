struct FxFaceGraphNode {
    int pad0[7];
    int unk1C;
    int FUN_00A14140(int value);
    bool vfunction7(int value);
};
// FUNCTION: 0x00A14750
bool FxFaceGraphNode::vfunction7(int value) {
    ((FxFaceGraphNode*)((char*)this + 0x1c))->FUN_00A14140(value);
    return true;
}
