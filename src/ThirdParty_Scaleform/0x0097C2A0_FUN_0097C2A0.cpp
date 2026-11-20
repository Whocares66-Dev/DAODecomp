struct GMatrix2D { float m[6]; void SetIdentity(); };
struct GFxDisplayTransform { int x,y; double xscale,yscale,rotation; GMatrix2D matrix; GFxDisplayTransform() { matrix.SetIdentity(); rotation=0.0; yscale=100.0; xscale=100.0; y=0; x=0; } };
struct GFxASCharacter {
 char pad0[0x84]; GFxDisplayTransform* unk84; char pad88[4]; unsigned short unk8C;
 GFxDisplayTransform* GetDisplayTransform(GFxDisplayTransform*) const;
 void FUN_0097C210(const GFxDisplayTransform&);
 void FUN_0097B020();
 void FUN_0097C2A0(bool);
};
// Initializes the display transform if needed and updates a character flag.
// FUNCTION: 0x0097C2A0
void GFxASCharacter::FUN_0097C2A0(bool value) {
 if (!unk84) { GFxDisplayTransform transform; FUN_0097C210(*GetDisplayTransform(&transform)); }
 if (value) { unk8C |= 0x1000; } else { unk8C &= 0xefff; }
 FUN_0097B020();
}


