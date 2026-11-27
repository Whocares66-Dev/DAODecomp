#include "gfx/GFxFunction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x00980BA0
void GASFunctionRefBase::Init(GASFunctionObject* function, UByte flags)
{
    Flags = flags;
    Function = function;
    if (!(flags & FuncRef_Weak) && function)
        function->AddRef();
    LocalFrame = 0;
}

// FUNCTION: 0x00980BD0
void GASFunctionRefBase::Init(GASFunctionObject& function, UByte flags)
{
    Flags = flags;
    Function = &function;
    LocalFrame = 0;
}

// FUNCTION: 0x00980BF0
void GASFunctionRefBase::DropRefs()
{
    if (!(Flags & FuncRef_Weak) && Function)
        Function->Release();
    Function = 0;
    if (!(Flags & FuncRef_Internal) && LocalFrame)
        LocalFrame->Release();
    LocalFrame = 0;
}

// FUNCTION: 0x00980CD0
void GASFunctionRefBase::Invoke(const GASFnCall& fn, const char* methodName) const
{
    Function->Invoke(fn, LocalFrame, methodName);
}

// Checks whether the referenced function object is a native C function.
// FUNCTION: 0x00980D10
bool GASFunctionRefBase::IsCFunction() const
{
    return Function->IsCFunction();
}

// FUNCTION: 0x00980E00
void GASFunctionRefBase::Init(const GASFunctionRefBase& source, UByte flags)
{
    Flags = flags;
    Function = source.Function;
    if (!(flags & FuncRef_Weak) && Function)
        Function->AddRef();
    LocalFrame = 0;
    if (source.LocalFrame)
        SetLocalFrame(source.LocalFrame, source.IsInternal());
}
