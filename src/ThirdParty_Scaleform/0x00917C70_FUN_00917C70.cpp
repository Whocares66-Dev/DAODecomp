namespace GMemory { void* __stdcall Alloc(unsigned); }
struct GFxMovieDefImpl;
struct GFxSprite;
struct GFxLogConstants { int value; GFxLogConstants(int x) throw():value(x) {} GFxLogConstants(const GFxLogConstants& x) throw():value(x.value) {} };
struct RefOps { void* unk; void (__fastcall *Release)(void*, int); };
struct Object { virtual void f00(); void FUN_0094E020(); };
struct GFxMovieRoot : Object {
 int unk4; RefOps* refs; char padC[0xb14];
 static void* operator new(unsigned n) { void* p=GMemory::Alloc(n); if (p) { ((int*)p)[1]=0x56471e89; ((unsigned*)p)[2]=0x9fe1234a; } return p; }
 GFxMovieRoot() throw();
 void FUN_00955340(int, GFxSprite*);
 virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03(); virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07(); virtual void f08(); virtual void f09(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24(); virtual void f25(); virtual void f26(); virtual void f27(); virtual void f28(); virtual void f29(); virtual float Advance(float, int);
};
struct GFxSprite { char pad[8]; RefOps* refs; char padC[0x1c4]; static void* operator new(unsigned n) { void* p=GMemory::Alloc(n); if (p) { ((int*)p)[1]=0x56471e89; ((unsigned*)p)[2]=0x9fe1234a; } return p; } GFxSprite(void*,GFxMovieDefImpl*,GFxMovieRoot*,void*,GFxLogConstants,int) throw(); void FUN_00964F80(int); };
struct Data { char pad[16]; void* unk10; __forceinline void* Get() throw() { return unk10; } };
struct GFxMovieDefImpl { char pad[0x1c]; Data* unk1C; GFxMovieRoot* FUN_00917C70(bool); };
// Creates a movie root and sprite, then initializes the root.
// FUNCTION: 0x00917C70
GFxMovieRoot* GFxMovieDefImpl::FUN_00917C70(bool advance) {
 GFxMovieRoot* root = new GFxMovieRoot;

 if (!root) return 0;
 GFxSprite* sprite = new GFxSprite(unk1C->Get(),this,root,0,0x40000,0);

 if (!sprite) { root->refs->Release(root,0); return 0; }
 sprite->FUN_00964F80(0); root->FUN_00955340(0,sprite); root->FUN_0094E020();
 if (advance) root->Advance(0.0f,0);
 sprite->refs->Release(sprite,0);
 return root;
}







