#include <stddef.h>
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct RefThing;
struct RefVTable { void (__thiscall *addref)(void*); void (__fastcall *release)(void*,int); };
struct RefThing { int pad[2]; RefVTable* vtable; };
struct State { void FUN_009B4050(RefThing*); };
struct Context { char pad[0x9d0]; State* state; };
struct Arg {};
struct GASValue { unsigned char type; int value; int unk8, unkC; GASValue() {} GASValue(int*); void FUN_00983360(); };
struct Object { bool FUN_00920270(Arg*,const char*,GASValue*); };
struct GASKeyAsObject { char pad[0x10]; Object object; char pad14[0x48]; RefThing* listener; GASKeyAsObject(State*) throw(); };
__forceinline void* operator new(size_t, void* p) { return p; }
int FUN_00937D70(); int FUN_009305A0(); int FUN_009305D0(); int FUN_00934320(); int FUN_00934380(); int FUN_00937E20();
// Creates a key object and registers its constants and methods.
// FUNCTION: 0x0093A060
GASKeyAsObject* FUN_0093A060(Arg* arg, Context* context) {
 State* state=context->state;
 if (state) ((RefThing*)state)->vtable->addref(state);
 state=context->state;
 void* mem=GMemory::Alloc(0x60);
 GASKeyAsObject* obj;
 if(mem) { ((int*)mem)[1]=0x56471e89; ((unsigned*)mem)[2]=0x9fe1234a; obj=new(mem) GASKeyAsObject(state); } else obj=0;
 Object* o=&obj->object;
 GASValue v0; v0.type=4; v0.value=8; o->FUN_00920270(arg,"BACKSPACE",&v0); if(v0.type>=5) v0.FUN_00983360();
 GASValue v1; v1.type=4; v1.value=20; o->FUN_00920270(arg,"CAPSLOCK",&v1); if(v1.type>=5) v1.FUN_00983360();
 GASValue v2; v2.type=4; v2.value=17; o->FUN_00920270(arg,"CONTROL",&v2); if(v2.type>=5) v2.FUN_00983360();
 GASValue v3; v3.type=4; v3.value=46; o->FUN_00920270(arg,"DELETEKEY",&v3); if(v3.type>=5) v3.FUN_00983360();
 GASValue v4; v4.type=4; v4.value=40; o->FUN_00920270(arg,"DOWN",&v4); if(v4.type>=5) v4.FUN_00983360();
 GASValue v5; v5.type=4; v5.value=35; o->FUN_00920270(arg,"END",&v5); if(v5.type>=5) v5.FUN_00983360();
 GASValue v6; v6.type=4; v6.value=13; o->FUN_00920270(arg,"ENTER",&v6); if(v6.type>=5) v6.FUN_00983360();
 GASValue v7; v7.type=4; v7.value=27; o->FUN_00920270(arg,"ESCAPE",&v7); if(v7.type>=5) v7.FUN_00983360();
 GASValue v8; v8.type=4; v8.value=36; o->FUN_00920270(arg,"HOME",&v8); if(v8.type>=5) v8.FUN_00983360();
 GASValue v9; v9.type=4; v9.value=45; o->FUN_00920270(arg,"INSERT",&v9); if(v9.type>=5) v9.FUN_00983360();
 GASValue v10; v10.type=4; v10.value=37; o->FUN_00920270(arg,"LEFT",&v10); if(v10.type>=5) v10.FUN_00983360();
 GASValue v11; v11.type=4; v11.value=34; o->FUN_00920270(arg,"PGDN",&v11); if(v11.type>=5) v11.FUN_00983360();
 GASValue v12; v12.type=4; v12.value=33; o->FUN_00920270(arg,"PGUP",&v12); if(v12.type>=5) v12.FUN_00983360();
 GASValue v13; v13.type=4; v13.value=39; o->FUN_00920270(arg,"RIGHT",&v13); if(v13.type>=5) v13.FUN_00983360();
 GASValue v14; v14.type=4; v14.value=16; o->FUN_00920270(arg,"SHIFT",&v14); if(v14.type>=5) v14.FUN_00983360();
 GASValue v15; v15.type=4; v15.value=32; o->FUN_00920270(arg,"SPACE",&v15); if(v15.type>=5) v15.FUN_00983360();
 GASValue v16; v16.type=4; v16.value=9; o->FUN_00920270(arg,"TAB",&v16); if(v16.type>=5) v16.FUN_00983360();
 GASValue v17; v17.type=4; v17.value=38; o->FUN_00920270(arg,"UP",&v17); if(v17.type>=5) v17.FUN_00983360();
 GASValue f0((int*)FUN_00937D70); o->FUN_00920270(arg,"addListener",&f0); if(f0.type>=5) f0.FUN_00983360();
 GASValue f1((int*)FUN_009305A0); o->FUN_00920270(arg,"getAscii",&f1); if(f1.type>=5) f1.FUN_00983360();
 GASValue f2((int*)FUN_009305D0); o->FUN_00920270(arg,"getCode",&f2); if(f2.type>=5) f2.FUN_00983360();
 GASValue f3((int*)FUN_00934320); o->FUN_00920270(arg,"isDown",&f3); if(f3.type>=5) f3.FUN_00983360();
 GASValue f4((int*)FUN_00934380); o->FUN_00920270(arg,"isToggled",&f4); if(f4.type>=5) f4.FUN_00983360();
 GASValue f5((int*)FUN_00937E20); o->FUN_00920270(arg,"removeListener",&f5); if(f5.type>=5) f5.FUN_00983360();
 state->FUN_009B4050(obj->listener); if(state) ((RefThing*)state)->vtable->release(state,0); return obj;
}

