#include <windows.h>
class GMemory { public: static void __stdcall Free(void* ptr) throw(); };
class GRefCountBaseImpl { public: int unk4; int unk8; int* unkC; virtual ~GRefCountBaseImpl() throw(); };
class GFxState : public GRefCountBaseImpl { public: virtual ~GFxState() {} };
class GFxFontResource { public: class DisposeHandler { public: ~DisposeHandler() throw(); }; };
class GFxFontCacheManager : public GFxState { public: int unk10[15]; GFxFontResource::DisposeHandler* handler; virtual ~GFxFontCacheManager(); };
// Releases the handler and chains through the state bases.
// FUNCTION: 0x009778A0
GFxFontCacheManager::~GFxFontCacheManager() { GFxFontResource::DisposeHandler* h = handler; if (h) { h->~DisposeHandler(); GMemory::Free(h); } }
