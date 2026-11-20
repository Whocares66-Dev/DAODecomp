struct GRefCountBaseImpl { virtual ~GRefCountBaseImpl() throw(); };
struct GFxState : GRefCountBaseImpl { virtual ~GFxState() throw() {} };
struct Holder { void Reset(); };
struct FUN_0090F140 { void Clear(); };
struct GFxTextClipboard : GFxState {
    char pad4[0x10];
    FUN_0090F140 unk14;
    virtual ~GFxTextClipboard() throw();
};
// Releases clipboard resources and destroys the state.
// FUNCTION: 0x009228C0
GFxTextClipboard::~GFxTextClipboard() throw() {
    ((Holder*)this)->Reset();
    unk14.Clear();
}
