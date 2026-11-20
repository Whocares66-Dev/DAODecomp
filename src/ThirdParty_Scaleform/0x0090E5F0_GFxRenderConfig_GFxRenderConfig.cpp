class GRefCountBaseImpl { public: GRefCountBaseImpl() throw(); virtual ~GRefCountBaseImpl() throw(); void SetRefCountMode(int) throw(); };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxState : public GRefCountBase<GFxState> { public: int unk04,unk08,unk0C,unk10; GFxState() { unk10=1; SetRefCountMode(1); } virtual ~GFxState(); };
struct Cfg { float b; Cfg() : b(1.0f) {} };
struct Zero { int a; Zero() : a(0) {} };
class GFxRenderConfig : public GFxState { public: GFxRenderConfig(); virtual ~GFxRenderConfig(); Zero unk14; Cfg cfg; int unk1C; float unk20; int unk24, unk28; };
// FUNCTION: 0x0090E5F0
GFxRenderConfig::GFxRenderConfig() { unk1C=0; unk20=1.2f; unk24=0; unk28=0; }
