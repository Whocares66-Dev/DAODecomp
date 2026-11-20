struct RefObject {
    int unk00[3];
    void FUN_009802B0();
};
struct RefHandle {
    int unk00;
    RefObject* object;
    // Decrements the referenced object's count, releases it at zero, and marks this handle invalid.
    void FUN_00951820();
};
// FUNCTION: 0x00951820
void RefHandle::FUN_00951820() {
    RefObject* object = this->object;
    if (--object->unk00[3] == 0) {
        object->FUN_009802B0();
    }
    this->unk00 = -2;
}
