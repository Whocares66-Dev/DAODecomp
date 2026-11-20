typedef struct {
    virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03();
    virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07();
    virtual void f08(); virtual void f09(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void* f15();
} Input;
class GFxConstShapeCharacterDef {
public:
    void FUN_00947B00(void*);
    void FUN_00948D20(Input* object);
};
// Passes the argument's virtual result to the resource data at offset 0x10.
// FUNCTION: 0x00948D20
void GFxConstShapeCharacterDef::FUN_00948D20(Input* object)
{
    void* result = object->f15();
    ((GFxConstShapeCharacterDef*)((char*)this + 0x10))->FUN_00947B00(result);
}
