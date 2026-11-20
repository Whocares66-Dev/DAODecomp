struct GLock { ~GLock(); };
struct Buffer;
void __fastcall FUN_00972AB0(Buffer*);
void __fastcall FUN_00972B60(unsigned*);
void __fastcall FUN_009759F0(void*);
void __fastcall FUN_00933BA0(void*);
void __fastcall FUN_0099E960(void*);
struct FUN_009D0C90 { void Dispose(); };
void __fastcall FUN_009DFED0(void*);
namespace GRenderer { struct EventHandler { virtual void f(); ~EventHandler(); }; }
namespace GFxFontResource { struct DisposeHandler { virtual ~DisposeHandler(); virtual void f(); }; }
inline GRenderer::EventHandler::~EventHandler() {}
inline GFxFontResource::DisposeHandler::~DisposeHandler() {}
// Cleans up owned resources and resets the handler base vtables.
// FUNCTION: 0x009776B0
void __fastcall FUN_009776B0(char* p) {
 FUN_009759F0(p);
 ((GLock*)(p+0x9fc))->~GLock();
 ((FUN_009D0C90*)(p+0x9a4))->Dispose();
 ((FUN_009D0C90*)(p+0x990))->Dispose();
 ((FUN_009D0C90*)(p+0x954))->Dispose();
 ((FUN_009D0C90*)(p+0x940))->Dispose();
 ((FUN_009D0C90*)(p+0x920))->Dispose();
 FUN_00933BA0(p+0x904);
 FUN_00972B60((unsigned*)(p+0x8ec));
 FUN_0099E960(p+0x8e8);
 FUN_009DFED0(p+0x38);
 FUN_00972AB0((Buffer*)(p+0x20));
 ((GRenderer::EventHandler*)(p+0xc))->~EventHandler();
 ((GFxFontResource::DisposeHandler*)(p+4))->GFxFontResource::DisposeHandler::~DisposeHandler();
}



