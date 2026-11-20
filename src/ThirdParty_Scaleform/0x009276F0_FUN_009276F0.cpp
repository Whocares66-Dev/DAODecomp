struct GRefCountBaseImpl { virtual ~GRefCountBaseImpl() throw(); int unk04, unk08, unk0C; GRefCountBaseImpl() throw(); void SetRefCountMode(int) throw(); };
struct GFxState : GRefCountBaseImpl { int unk10; __forceinline GFxState() : unk10(0x18) { SetRefCountMode(1); } };
struct GFxTextKeyMap : GFxState { volatile int unk14, unk18, unk1C; GFxTextKeyMap(); };
// Initializes a text key map and its state.
// FUNCTION: 0x009276F0
GFxTextKeyMap::GFxTextKeyMap() { unk14 = 0; unk18 = 0; unk1C = 0; }



