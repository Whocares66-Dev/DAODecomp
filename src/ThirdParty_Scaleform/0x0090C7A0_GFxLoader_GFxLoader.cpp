namespace GMemory { void* __stdcall Alloc(unsigned int); }
class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int unk4, unk8, unkC;
    GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned int);
    static void* operator new(unsigned int n) { void* p = GMemory::Alloc(n); if (p) { ((int*)p)[1]=0x56471e89; ((unsigned int*)p)[2]=0x9fe1234a; } return p; }
};
class GFxResourceLib : public GRefCountBaseImpl { public: int unk10, unk14; GFxResourceLib() throw(); };
class GFxImageCreator : public GRefCountBaseImpl { public: int pad[12]; GFxImageCreator(GFxResourceLib*) throw(); };
class GFxState : public GRefCountBaseImpl { public: int unk10; __forceinline GFxState() throw() { unk10=13; SetRefCountMode(1); } };
class GFxParseControl : public GFxState { public: int unk14; __forceinline GFxParseControl() throw() { unk14=0; } };
class GFxSharedState {
public:
 virtual void vf00();
 virtual ~GFxSharedState() throw() {}
 virtual void FUN_0090C2C0(int, void*);
 virtual void vf0C(); virtual void vf10();
 GFxImageCreator* impl; GFxResourceLib* stateBag;
};
class GFxLoader : public GFxSharedState {
public:
 virtual void vf00(); virtual ~GFxLoader() throw(); virtual void vf14();
 GFxLoader(void** a, void** b, void** c) throw();
};
// FUNCTION: 0x0090C7A0
GFxLoader::GFxLoader(void** a, void** b, void** c) throw() {
 stateBag = new GFxResourceLib;
 impl = new GFxImageCreator(stateBag);
 if (impl) {
  ((void (__thiscall ***)(void*, int, void*))this)[0][2](this, 10, *a);
  GFxParseControl* p = new GFxParseControl;
  ((void (__thiscall ***)(void*, int, void*))this)[0][2](this, 13, p);
  if (p) { typedef void (__fastcall *Release)(void*, int); ((Release**)p)[2][1](p, 0); }
  ((void (__thiscall ***)(void*, int, void*))this)[0][2](this, 29, *b);
  ((void (__thiscall ***)(void*, int, void*))this)[0][2](this, 28, *c);
 }
}


