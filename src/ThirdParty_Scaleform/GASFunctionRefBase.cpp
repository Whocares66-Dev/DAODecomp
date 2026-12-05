// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFunction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxObjectProto.h"

// FUNCTION: 0x00980BA0
void GASFunctionRefBase::Init(GASFunctionObject *function, UByte flags)
{
    Flags = flags;
    Function = function;
    if (!(flags & FuncRef_Weak) && function)
        function->AddRef();
    LocalFrame = 0;
}

// FUNCTION: 0x00980BD0
void GASFunctionRefBase::Init(GASFunctionObject &function, UByte flags)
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

// FUNCTION: 0x00980C30
void GASFunctionRefBase::SetInternal(bool internal)
{
    if (LocalFrame && IsInternal() != internal)
    {
        if (!IsInternal())
            LocalFrame->Release();
        else
            LocalFrame->AddRef();
    }
    if (internal)
        Flags |= FuncRef_Internal;
    else
        Flags &= ~FuncRef_Internal;
}

// FUNCTION: 0x00980C80
void GASFunctionRefBase::SetLocalFrame(GASLocalFrame *frame, bool internal)
{
    if (LocalFrame && !IsInternal())
        LocalFrame->Release();
    LocalFrame = frame;
    if (internal)
        Flags |= FuncRef_Internal;
    else
        Flags &= ~FuncRef_Internal;
    if (frame && !IsInternal())
        frame->AddRef();
}

// FUNCTION: 0x00980CD0
void GASFunctionRefBase::Invoke(const GASFnCall &fn, const char *methodName) const
{
    Function->Invoke(fn, LocalFrame, methodName);
}

// Checks whether the referenced function object is a native C function.
// FUNCTION: 0x00980D10
bool GASFunctionRefBase::IsCFunction() const
{
    return Function->IsCFunction();
}

void GASFunctionRefBase::operator()(const GASFnCall &fn) const
{
    Invoke(fn);
}

bool GASFunctionRefBase::operator==(const GASFunctionRefBase &other) const
{
    return Function == other.Function;
}

// FUNCTION: 0x00980ED0
bool GASFunctionRefBase::operator==(const GASCFunctionPtr f) const
{
    if (f == NULL)
        return Function == NULL;
    return IsCFunction() && static_cast<GASCFunctionObject *>(Function)->pFunction == f;
}

bool GASFunctionRefBase::operator!=(const GASFunctionRefBase &other) const
{
    return Function != other.Function;
}

// FUNCTION: 0x00980E00
void GASFunctionRefBase::Init(const GASFunctionRefBase &source, UByte flags)
{
    Flags = flags;
    Function = source.Function;
    if (!(flags & FuncRef_Weak) && Function)
        Function->AddRef();
    LocalFrame = 0;
    if (source.LocalFrame)
        SetLocalFrame(source.LocalFrame, source.IsInternal());
}

// FUNCTION: 0x00980E50
void GASFunctionRefBase::Assign(const GASFunctionRefBase &other)
{
    if (this != &other)
    {
        GASFunctionObject *old = Function;
        if (!(Flags & FuncRef_Weak) && old && old != other.Function)
            old->Release();
        Function = other.Function;
        if (!(Flags & FuncRef_Weak) && Function && old != other.Function)
            Function->AddRef();
        if (other.LocalFrame)
            SetLocalFrame(other.LocalFrame, other.IsInternal());
        else
            SetLocalFrame(0, false);
    }
}

// From src/ThirdParty_Scaleform/0x00980F10_FUN_00980F10.cpp
// FUNCTION: 0x00980F10
bool GASFunctionRefBase::operator!=(const GASCFunctionPtr f) const
{
    if (f == NULL)
        return Function != NULL;
    return IsCFunction() && static_cast<GASCFunctionObject *>(Function)->pFunction == f;
}

// Calls Init(GASFunctionObject &) above with this unit's knowledge of its registers.
// FUNCTION: 0x009825D0 GASPrototype<GASObject,GASEnvironment>::InitFunctionMembers
template void GASPrototype<GASObject, GASEnvironment>::InitFunctionMembers(GASStringContext *, const GASNameFunction *,
                                                                           GASObject *);
