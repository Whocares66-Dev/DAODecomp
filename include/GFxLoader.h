#pragma once
namespace GMemory { void* __stdcall Alloc(unsigned int); }
class GRefCountBaseImpl {
public:
 virtual ~GRefCountBaseImpl() throw();
 int unk4, unk8, unkC;
 GRefCountBaseImpl() throw();
 bool SetRefCountMode(unsigned int);
 static void* operator new(unsigned int n) { void* p = GMemory::Alloc(n); if (p) { ((int*)p)[1]=0x56471e89; ((unsigned int*)p)[2]=0x9fe1234a; } return p; }
};
template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl { public: __forceinline GRefCountBase() throw() {} };
class GFxResourceLib : public GRefCountBaseImpl { public: int unk10, unk14; GFxResourceLib() throw(); };
class GFxImageCreator : public GRefCountBaseImpl { public: int pad[12]; GFxImageCreator(GFxResourceLib*) throw(); };
class GFxFileConstants { public: int FUN_00915070(char* name, unsigned int flags); };
class GFxSharedState : public GFxFileConstants {
public:
 virtual void vf00();
 virtual ~GFxSharedState() throw() {}
 virtual void FUN_0090C2C0(int, void*);
 virtual void vf0C(); virtual void vf10();
 GFxImageCreator* impl; GFxResourceLib* stateBag;
};
class GFxLoader : public GFxSharedState {
public:
 virtual void vf00();
 virtual ~GFxLoader() throw();
 virtual int vfunction6(unsigned int value);
 int CreateMovie(char* name, unsigned int flags);
 GFxLoader(void** a, void** b, void** c) throw();
};






