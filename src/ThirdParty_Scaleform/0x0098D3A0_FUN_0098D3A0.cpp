namespace GMemory { void __stdcall Free(void*); }
struct GRefCountBaseImpl { virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
struct RefVtable { void* unk0; void (__fastcall *release)(void*, int); };
struct RefObject { int pad[2]; RefVtable* table; };
struct RefPtr { RefObject* p; ~RefPtr() throw() { if (p) p->table->release(p, 0); } };
struct TContainer { void* p; int pad[2]; void FUN_0098C1B0(int); ~TContainer() throw() { FUN_0098C1B0(0); if (p) GMemory::Free(p); } };
struct GFxStyledText : GRefCountBaseImpl { RefPtr a; TContainer b; RefPtr c, d; void FUN_0098C2B0(); virtual ~GFxStyledText() throw(); };
// Clears the text and releases its owned storage and references.
// FUNCTION: 0x0098D3A0
GFxStyledText::~GFxStyledText() throw() { FUN_0098C2B0(); }

