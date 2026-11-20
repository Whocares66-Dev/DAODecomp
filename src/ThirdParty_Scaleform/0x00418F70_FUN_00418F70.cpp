struct FUN_00418F70_Object {
    virtual ~FUN_00418F70_Object();
    volatile int unk04;
    void FUN_00418F70();
};
// Decrements the reference count and deletes the object at zero.
// FUNCTION: 0x00418F70
void FUN_00418F70_Object::FUN_00418F70() {
    --unk04;
    if (unk04 == 0) delete this;
}
