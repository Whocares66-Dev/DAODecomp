#pragma once
#include "GFxLogBase.h"
#include "GFxState.h"
#include "GRefCountBase.h"

#include <windows.h>
#include <stdarg.h>
#include <stddef.h>






class GFxLog : public GFxState, public GFxLogBase<GFxLog> {
public:
    virtual ~GFxLog() throw();
    virtual void FUN_0090CED0(int, const char*, va_list);
};
