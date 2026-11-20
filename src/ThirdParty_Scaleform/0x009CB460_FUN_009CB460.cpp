class GFxHolder {
public:
    virtual void unk0();
    virtual void Invoke(int, int, int*);
};
class FUN_00982E00_type {
public:
    virtual void unk0();
    virtual bool unk4();
    GFxHolder* Forward();
};
// Invokes the returned object's slot 1 when the input passes its slot 1 check.
// FUNCTION: 0x009CB460
void FUN_009CB460(FUN_00982E00_type* object, int arg, int value)
{
    if (object->unk4()) {
        GFxHolder* result = object->Forward();
        if (result)
            result->Invoke(0x21, arg, &value);
    }
}
