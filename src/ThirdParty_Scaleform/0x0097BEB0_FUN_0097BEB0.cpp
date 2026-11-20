class GFxGenericCharacter;

struct GFxCharacterOwner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Notify(int param, GFxGenericCharacter* ch);
};

class GFxGenericCharacter {
public:
    virtual void v0();
    char pad[0x68];
    GFxCharacterOwner* owner;
    void vfunction25(int param);
};

// FUNCTION: 0x0097BEB0
void GFxGenericCharacter::vfunction25(int param)
{
    owner->Notify(param, this);
}
