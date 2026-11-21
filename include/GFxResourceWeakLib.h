#pragma once
class GFxResource;
class GRefCountBaseImpl {
public:
 virtual ~GRefCountBaseImpl() throw();
 GRefCountBaseImpl();
 void SetRefCountMode(int) throw();
 void AddRef();
 char pad[12];
};
class GLock {
public:
 GLock(int) throw();
 ~GLock() throw();
 void Lock(); void Unlock();
 void FUN_0090B720(GFxResource**);
 char data[20];
};
class GFxResource : public GRefCountBaseImpl { public: void Release(); };
struct KeyInterface { virtual void f0(); virtual void f1(); virtual void Release(int); virtual void f3(); virtual unsigned Hash(int); };
struct Key { KeyInterface* iface; int value; };
struct Resource { virtual void f0(); virtual Key* GetKey(Key*); int pad4; void* unk8; };
struct Table;
struct LookupTable;
struct TableHolder { LookupTable* table; int FUN_0090B250(Key*, int); void FUN_0090B410(Key*); };
struct ResourceData;
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxResourceLibBase : public GRefCountBase<GFxResourceLibBase> { public: virtual void FUN_0090C100(Resource*) = 0; virtual void FUN_0090BFB0(GFxResource*) = 0; virtual void FUN_0090C030(GFxResource*) = 0; };
class GFxResourceWeakLib : public GFxResourceLibBase {
public:
 GFxResourceWeakLib(int);
 virtual ~GFxResourceWeakLib() throw();
 virtual void FUN_0090BFB0(GFxResource*);
 virtual void FUN_0090C030(GFxResource*);
 virtual void FUN_0090C100(Resource*);
 union { int unk10; ResourceData* resourceData; GFxResourceWeakLib* target; };
 GLock lock;
 union { Table* table; TableHolder holder; int unk28; };
};
