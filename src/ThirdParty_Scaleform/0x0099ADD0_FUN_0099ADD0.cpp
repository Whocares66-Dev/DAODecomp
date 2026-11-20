struct GASObjectInterface {
    void* vfunction15(void* param_1);
};
struct SomeObject { void FUN_00980BA0(int, int); };
// FUNCTION: 0x0099ADD0
void* GASObjectInterface::vfunction15(void* param_1) {
    ((SomeObject*)param_1)->FUN_00980BA0(0, 0);
    return param_1;
}
