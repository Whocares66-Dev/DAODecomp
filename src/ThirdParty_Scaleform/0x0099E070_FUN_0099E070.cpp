struct GFxState;
typedef void (__thiscall *StateCall)(GFxState*);
struct GFxState { int unk0, unk4; StateCall* unk8; };
class GFxSharedState { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual GFxState* f3(int); };
class GFxFontManagerStates { public: void* unk0; GFxState* unk4; GFxState* unk8; GFxState* unkC; GFxState* unk10; GFxSharedState* unk14; GFxState* FUN_0099E070(int); };
// Returns a cached state, or delegates to the underlying state provider.
// FUNCTION: 0x0099E070
GFxState* GFxFontManagerStates::FUN_0099E070(int type) {
 if (type == 0x12) { GFxState* p = unk4; if (p) p->unk8[0](p); return unk4; }
 if (type == 0x14) { GFxState* p = unk8; if (p) p->unk8[0](p); return unk8; }
 if (type == 0x13) { GFxState* p = unkC; if (p) p->unk8[0](p); return unkC; }
 if (type == 3) { GFxState* p = unk10; if (p) p->unk8[0](p); return unk10; }
 return unk14->f3(type);
}

