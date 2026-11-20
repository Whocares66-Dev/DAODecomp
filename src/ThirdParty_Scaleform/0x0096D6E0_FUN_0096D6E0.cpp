class GFxASCharacter { public: void vfunction53(void*); };
class GFxSpriteOwner { public: void FUN_0096D640(char); };
class ScaleformThing { public: bool FUN_00967F80(); };
class Outer {};
class Inner { public: virtual void v0(); virtual void v1(); virtual int v2(); Outer* ToOuter(); };
class Arg { public: char pad[0x6c]; Inner inner; };
void __fastcall FUN_00964E90(Outer*);
class GFxSprite : public GFxASCharacter { public: void FUN_0096D6E0(Arg*); };
// Updates the sprite after forwarding the character event.
// FUNCTION: 0x0096D6E0
void GFxSprite::FUN_0096D6E0(Arg* p) {
    GFxASCharacter::vfunction53(p);
    if (p->inner.v2() == 2 && ((ScaleformThing*)p->inner.ToOuter())->FUN_00967F80())
        ((GFxSpriteOwner*)this)->FUN_0096D640(1);
    FUN_00964E90((Outer*)this);
}
