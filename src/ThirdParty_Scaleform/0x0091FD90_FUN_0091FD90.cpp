#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
struct GFxCharacter {
    virtual ~GFxCharacter();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual bool vf18(GASEnvironment*, char*, GASValue*);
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
    virtual GASEnvironment* vf5C();
    int unk4[26];
};
struct GFxASCharacter : GFxCharacter, GASObjectInterface {
    virtual bool vf13(GASEnvironment*, char*, GASValue*);
};
// Passes the primary character's slot-23 result and the last two arguments to interface slot 6.
// FUNCTION: 0x0091FD90
bool GFxASCharacter::vf13(GASEnvironment* a, char* b, GASValue* c)
{
    return ((GFxCharacter*)((char*)this + 0x6c))->vf18(vf5C(), b, c);
}



