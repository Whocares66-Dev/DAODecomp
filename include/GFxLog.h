#pragma once

#include <windows.h>
#include <stdarg.h>
#include <stddef.h>

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int unk04, unk08, unk0C;
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {};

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
