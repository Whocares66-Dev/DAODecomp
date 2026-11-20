class FUN_00990D90_Object {
public:
    virtual void vf00();
    virtual void vf04(int);
    int pad04[3];
    FUN_00990D90_Object* unk10;
    void FUN_0098D5B0(int, int);
    void FUN_00990D90(int, int);
};

// Forwards two arguments to the object at +0x10 and invokes virtual slot 1.
// FUNCTION: 0x00990D90
void FUN_00990D90_Object::FUN_00990D90(int a, int b) {
    unk10->FUN_0098D5B0(a, b);
    vf04(0x106);
}
