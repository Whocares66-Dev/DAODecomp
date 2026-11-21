#pragma once
#include <new>
class GRefCountBaseImpl { public: GRefCountBaseImpl(); bool SetRefCountMode(unsigned int); virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};
class GFxFileConstants {}; class GFxLogConstants {};
struct HashObject { int pad[4]; int value; };
struct HashNode { int next; int key; HashObject* object; };
struct HashEntries { int unk0; int mask; HashNode nodes[1]; };
struct State; struct RefOps { void (__thiscall *AddRef)(State*); };
struct State { char pad[8]; RefOps* ops; };
struct Entry { State* state; int unk4, unk8; };
struct TableData { int unk0; int mask; int unk8, unkC; Entry entries[1]; };
void __fastcall FUN_009151B0(void*) throw();
struct HashTable { union { HashEntries* entries; TableData* data; }; HashTable() : entries(0) {} ~HashTable() throw() { FUN_009151B0(this); } int Find(const int*, int); };
class GLock { public: GLock(unsigned int) throw(); ~GLock(); void Lock(); void Unlock(); char pad[24]; };
struct LockStorage { char bytes[24]; __forceinline LockStorage(unsigned n) { new (this) GLock(n); } };
class GFxSharedState : public GFxFileConstants { public: virtual void* GetState(); virtual ~GFxSharedState() throw() {} void FUN_00915610(unsigned, void*); HashObject* FUN_00915680(int); void FUN_00915710(State**, const int*, unsigned); virtual void FUN_0090C2C0(unsigned k, void* v) { FUN_00915610(k,v); } virtual HashObject* FUN_0090C2E0(int k) { return FUN_00915680(k); } virtual void FUN_0090C300(State** o, const int* k, unsigned n) { FUN_00915710(o,k,n); } };
template<class T> class GFxLogBase : public GFxLogConstants { public: virtual ~GFxLogBase() throw() {} virtual bool vf04() { return true; } };
class StateInterface { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void Get(State**, const int*, unsigned); };
struct Parent { char pad[16]; StateInterface iface; };
class GFxSharedStateImpl : public GRefCountBase<GFxSharedStateImpl>, public GFxSharedState, public GFxLogBase<GFxSharedStateImpl> {
public:
 struct Ptr { int* p; Ptr() : p(0) {} ~Ptr() throw() { if (p) ((void (__fastcall *)(void*, int))((void***)p)[2][1])(p, 0); } operator int*() const { return p; } void** operator[](int i) { return ((void***)p)[i]; } };
 Ptr unk1C; HashTable unk20; GLock unk24;
 GFxSharedStateImpl(int*) throw(); virtual ~GFxSharedStateImpl() throw(); virtual void* GetState();
 void FUN_00915500(unsigned*); void FUN_009155A0(void**); virtual void FUN_0090C2C0(unsigned, void*); virtual HashObject* FUN_0090C2E0(int); virtual void FUN_0090C300(State**, const int*, unsigned);
};







