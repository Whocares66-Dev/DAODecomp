#pragma once
#include <new>
class GRefCountBaseImpl { public: GRefCountBaseImpl() throw(); virtual ~GRefCountBaseImpl() throw(); int unk4; int unk8; int unkC; };
struct Value { unsigned char type; char pad[15]; void FUN_00983360(); ~Value() throw() { if (type >= 5) FUN_00983360(); } };
struct Entry { int pad[4]; void FUN_0099E960(); };
struct Object { int pad[2]; void **vtable; };
struct Container { int unk0; Object *p; int unk8; void FUN_00924F90(); };
template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};
class GASLocalFrame : public GRefCountBase<GASLocalFrame> {
public:
 Container container; Entry entry; int a[4], b[4];
 GASLocalFrame() throw() { for (int i=0;i<7;i++) ((int*)&container)[i]=0; *(char*)a=0; *(char*)b=0; }
 virtual ~GASLocalFrame() throw();
 static GASLocalFrame* __fastcall FUN_00939360(char* p);
};





