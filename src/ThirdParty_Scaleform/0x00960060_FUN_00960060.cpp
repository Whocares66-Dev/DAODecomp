namespace GMemory { void __stdcall Free(void*); }
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int unk4, unk8, unkC; };
template<class T, int N> class GPodBVector { public: int data[5]; ~GPodBVector() throw(); };
template<class T> class GFxCompactedFont { public: GRefCountBaseImpl base; int pad10[7]; void* unk2C; ~GFxCompactedFont() throw() { if (unk2C) GMemory::Free(unk2C); } };
class GFxFont : public GRefCountBaseImpl { public: virtual ~GFxFont() throw() {} int pad10[4]; };
template<class T> class GPtr { public: T* p; ~GPtr() throw() { if (p) { void (__fastcall *f)(T*, int) = (void (__fastcall *)(T*, int))(*(void*** )((char*)p + 8))[1]; f(p, 0); } } };
class GFxFontDataCompactedSwf : public GFxFont { public: GPtr<void> unk20; GPodBVector<unsigned char,12> unk24; GFxCompactedFont<GPodBVector<unsigned char,12> > unk38; virtual ~GFxFontDataCompactedSwf() throw(); };
// Destroys the compacted font and its storage.
// FUNCTION: 0x00960060
GFxFontDataCompactedSwf::~GFxFontDataCompactedSwf() throw() {}

