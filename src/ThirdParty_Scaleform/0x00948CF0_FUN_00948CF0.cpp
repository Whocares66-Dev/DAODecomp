class GFxShapeNoStyles {
public:
    void vfunction9(int);
};
class GFxShapeCharacterDef {
    char pad0[0x10];
    GFxShapeNoStyles shape;
public:
    void FUN_00948CF0(void* arg);
};
// Passes the argument's virtual result to the embedded shape.
// FUNCTION: 0x00948CF0
void GFxShapeCharacterDef::FUN_00948CF0(void* arg) {
    typedef int (__thiscall *Method)(void*);
    int result = ((Method*)(*(void***)arg))[15](arg);
    shape.vfunction9(result);
}
