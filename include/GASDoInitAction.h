#pragma once

#include <new>

class GRefCountBaseImpl {
public:
 virtual ~GRefCountBaseImpl() throw();
 unsigned unk4, unk8, unkC;
};

struct ActionData { int unk0, unk4, unk8, unkC; char* unk10; unsigned unk14; };

class GASActionBuffer : public GRefCountBaseImpl {
public:
 GASActionBuffer(int* ctx, ActionData* data) throw();
 int pad[6];
};

struct ASContext { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
 virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
 virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
 virtual char* GetTarget() throw();
 void FUN_00967090(GASActionBuffer*, int); };

class GASExecuteTag {
public:
 virtual ~GASExecuteTag() throw() {}
 virtual void FUN_00938050(ASContext*);
 virtual void FUN_00937FD0(void*, int);
 virtual void vf0c();
 virtual void vf10();
 virtual bool vf14();
 virtual bool vf18();
 virtual bool vf1c();
 virtual void vf20();
};
class GASDoAction : public GASExecuteTag {
public:
 virtual ~GASDoAction() throw();
 virtual void FUN_00938050(ASContext*);
 virtual void FUN_00937FD0(void*, int);
 virtual bool vf18();
 ActionData* unk4;
 void FUN_00937ED0(void*);
};
struct Loader;

class GASDoInitAction : public GASDoAction {
public:
 virtual void FUN_00938050(ASContext* ctx);
 virtual bool vf18();
 static void __stdcall FUN_00938180(Loader* loader, int* tag);
 GASDoInitAction() {}
};
