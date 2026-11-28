class GFxASCharacter;
class GASStringContext;
class GASString;
struct GFxHandler
{
    char pad0[8];
    struct RefVTable
    {
        void(__thiscall *add)(GFxHandler *);
        void(__fastcall *release)(GFxHandler *, int);
    } *unk8;
    int unkC;
    struct CallVTable
    {
        void *pad[11];
        bool(__thiscall *call)(void *, GASStringContext *, unsigned *, bool);
    } *unk10;
};
struct GFxCharacterVTable
{
    void *pad0[54];
    GFxHandler *(__thiscall *get)(GFxASCharacter *);
    void *padDC[4];
    unsigned(__thiscall *flags)(GFxASCharacter *);
};
struct GFxASCharacterView
{
    GFxCharacterVTable *table;
};
class GFxASCharacter
{
  public:
    int FUN_0097ED00(unsigned *);
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
};
extern bool __cdecl FUN_0097BA20(unsigned *, int);
// Tests a character flag and otherwise delegates to its handler.
// FUNCTION: 0x0097F0C0
bool GFxASCharacter::HasMember(GASStringContext *a, const GASString &name, bool c)
{
    unsigned *b = (unsigned *)&name;

    if (FUN_0097BA20(b, 0))
    {
        GFxASCharacter *owner = (GFxASCharacter *)((char *)this - 0x6c);
        int index = owner->FUN_0097ED00(b);
        if (index != -1 && index <= 31 && ((1 << index) & ((GFxASCharacterView *)owner)->table->flags(owner)))
            return true;
    }
    GFxASCharacter *owner = (GFxASCharacter *)((char *)this - 0x6c);
    GFxHandler *handler = ((GFxASCharacterView *)owner)->table->get(owner);
    if (handler)
    {
        handler->unk8->add(handler);
        bool result = handler->unk10->call(&handler->unk10, a, b, c);
        handler->unk8->release(handler, 0);
        return result;
    }
    return false;
}
