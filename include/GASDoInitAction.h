#pragma once
#include "GASDoAction.h"

#include <new>

struct ASContext
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual char *GetTarget() throw();
    void FUN_00967090(GASActionBuffer *, int);
};

class GASDoInitAction : public GASDoAction
{
  public:
    virtual void NoOp_4(void *p);
    virtual bool vf18();
    static void __stdcall FUN_00938180(Loader *loader, int *tag);
    GASDoInitAction()
    {
    }
};
