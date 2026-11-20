class GFxEditTextCharacter {
public:
    class TextDocumentListener {
    public:
        void FUN_009208D0(int);
    };
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual GFxEditTextCharacter* f16();
    char pad[0x9c6];
    char unk9CA;
};

// Marks the character returned by the enclosing object's virtual method dirty.
// FUNCTION: 0x009208D0
void GFxEditTextCharacter::TextDocumentListener::FUN_009208D0(int)
{
    GFxEditTextCharacter* owner = (GFxEditTextCharacter*)((char*)this - 0xd4);
    GFxEditTextCharacter* result = owner->f16();
    if (result) result->unk9CA = 1;
}
