class GFxTextFormat;
class TextData {
public:
    void FUN_0098BE70(GFxTextFormat*, void*, int);
};
class FUN_00990DC0_Object {
public:
    virtual void vf0();
    virtual void vf4(int);
    int pad04[3];
    TextData* unk10;
    char pad14[0x13a];
    unsigned char unk14E;
    void FUN_00990DC0(GFxTextFormat*, void*, int);
};
// Clears a flag, forwards the format arguments, and notifies the object.
// FUNCTION: 0x00990DC0
void FUN_00990DC0_Object::FUN_00990DC0(GFxTextFormat* format, void* arg, int value)
{
    unk14E &= 0xef;
    unk10->FUN_0098BE70(format, arg, value);
    vf4(1);
}
