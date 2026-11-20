class GMemory { public: static void __stdcall Free(void*); };
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); };
struct UnknownObject; struct UnknownInterface { void* unused; void (__fastcall *destroy)(UnknownObject*, int); };
struct UnknownObject { int pad[2]; UnknownInterface* iface; };
struct ObjectRef { UnknownObject* ptr; ~ObjectRef() throw() { if (ptr) ptr->iface->destroy(ptr, 0); } };
struct Buffer { void* ptr; ~Buffer() throw() { if (ptr) GMemory::Free(ptr); } };
class GFxFont : public GRefCountBaseImpl {
public:
 virtual ~GFxFont() throw() {}
 int pad[7];
};
class GFxFontDataCompactedGfx : public GFxFont {
 ObjectRef unk20;
 int pad24[2];
 Buffer unk2C;
 struct Data : GRefCountBaseImpl { int pad[10]; Buffer unk2C; } data;
public: virtual ~GFxFontDataCompactedGfx() throw();
};
// Releases the compacted font data and its base font resources.
// FUNCTION: 0x00960150
GFxFontDataCompactedGfx::~GFxFontDataCompactedGfx() throw() {}

