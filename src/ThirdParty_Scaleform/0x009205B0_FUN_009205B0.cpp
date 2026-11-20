struct Holder { int unk00, unk04, unk08, unk0C; void* ptr; void Release(); };
struct GRefCountBaseImpl { ~GRefCountBaseImpl(); };
struct GFxTextParagraphFormat { virtual ~GFxTextParagraphFormat(); virtual void vf1(); int unk04, unk08, unk0C; void* ptr; GFxTextParagraphFormat(); };
// FUNCTION: 0x009205B0
GFxTextParagraphFormat::GFxTextParagraphFormat() {
    ((Holder*)this)->Release();
    ((GRefCountBaseImpl*)this)->~GRefCountBaseImpl();
    __assume(0);
}
