#pragma once
#include "GRefCountBase.h"

#include <windows.h>
#include <stdarg.h>
#include <stddef.h>

class GFxState : public GRefCountBase<GFxState> {
public:
    virtual ~GFxState() throw();
    int unk10;
};

class GFxLogConstants {};

template<class T> class GFxLogBase : public GFxLogConstants {
public:
    virtual ~GFxLogBase() throw();
    virtual bool vf04() { return true; }
};

class GFxLog : public GFxState, public GFxLogBase<GFxLog> {
public:
    virtual ~GFxLog() throw();
    virtual void FUN_0090CED0(int, const char*, va_list);
};
