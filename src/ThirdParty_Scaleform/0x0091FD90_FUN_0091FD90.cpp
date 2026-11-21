struct GFxCharacter {
    virtual ~GFxCharacter();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual int vf5C();
    int unk4[26];
};
struct GASObjectInterface {
    virtual ~GASObjectInterface();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual bool vf18(int, int, int);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual bool FUN_0091FD90(int, int, int);
};
struct GFxASCharacter : GFxCharacter, GASObjectInterface {
    virtual bool FUN_0091FD90(int, int, int);
};
// Passes the primary character's slot-23 result and the last two arguments to interface slot 6.
// FUNCTION: 0x0091FD90
bool GFxASCharacter::FUN_0091FD90(int a, int b, int c)
{
    return ((GASObjectInterface*)((char*)this + 0x6c))->vf18(vf5C(), b, c);
}
