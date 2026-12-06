// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxObjectProto.h"
#include "gfx/GFxFunction.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxValue.h"
#include "gfx/GFunctions.h"

// === FROM GASFunctionObject.cpp ===

// Emits GASFunctionObject::GetObjectType (returns Object_Function = 0x17,
// GASObjectInterface slot 2).

// From src/ThirdParty_Scaleform/0x00980B60_FUN_00980B60.cpp
// FUNCTION: 0x00980B60
GASEnvironment *GASCFunctionObject::GetEnvironment(const GASFnCall &fn, GPtr<GFxASCharacter> *ptargetCh)
{
    return fn.Env;
}

// From src/ThirdParty_Scaleform/0x00980B70_FUN_00980B70.cpp
// FUNCTION: 0x00980B70
bool GASCFunctionObject::operator==(const GASFunctionObject &f) const
{
    return f.IsCFunction() && pFunction == static_cast<const GASCFunctionObject &>(f).pFunction;
}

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

// === FROM GASCFunctionObject.cpp ===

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

GASCFunctionObject::GASCFunctionObject(GASEnvironment *penv) : GASFunctionObject(0), pFunction(0)
{
}

// FUNCTION: 0x00980D20 GASObjectInterface::Set_constructor

// Gives the function the prototype's __proto__ and, when the prototype has
// one, its constructor.
// FUNCTION: 0x00980D80
void GASFunctionObject::SetProtoAndCtor(GASStringContext *psc, GASObject *pprototype)
{
    Set__proto__(psc, pprototype);
    GASFunctionRef ctor = pprototype->Get_constructor(psc);
    if (!ctor.IsNull())
        Set_constructor(psc, ctor);
}

// From src/ThirdParty_Scaleform/0x00980DE0_FUN_00980DE0.cpp
// FUNCTION: 0x00980DE0
GASFunctionRef GASFunctionObject::ToFunction()
{
    return GASFunctionRef(this);
}

// === FROM GASFunctionRefBase.cpp ===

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

// FUNCTION: 0x00980ED0
bool GASFunctionRefBase::operator==(const GASCFunctionPtr f) const
{
    if (f == NULL)
        return Function == NULL;
    return IsCFunction() && static_cast<GASCFunctionObject *>(Function)->pFunction == f;
}

// From src/ThirdParty_Scaleform/0x00980F10_FUN_00980F10.cpp
// FUNCTION: 0x00980F10
bool GASFunctionRefBase::operator!=(const GASCFunctionPtr f) const
{
    if (f == NULL)
        return Function != NULL;
    return IsCFunction() && static_cast<GASCFunctionObject *>(Function)->pFunction == f;
}

template <> GASPrototype<GASObject>::GASPrototype(GASStringContext *psc, GASObject *pprototype);

// === COMDATs from GWeakPtr.cpp ===
// FUNCTION: 0x00980F50 GWeakPtr<GFxMovieRoot>::operator GPtr<GFxMovieRoot>

// From src/ThirdParty_Scaleform/0x00980FA0_FUN_00980FA0.cpp
// FUNCTION: 0x00980FA0
GASValue GASEnvironment::CallTop(int offArg) const
{
    if (CallStack.TopIndex() < (UInt)offArg)
        return GASValue(GASValue::NULLTYPE);
    else
        return GASValue(CallStack.Top(offArg)->GetPtr());
}

// From src/ThirdParty_Scaleform/0x00981020_FUN_00981020.cpp
// FUNCTION: 0x00981020
void GASSuperObject::ResetAltProto()
{
    if (SavedProto)
    {
        SuperProto = SavedProto;
        SavedProto = NULL;
        pProto = SuperProto;
    }
}

void GASFunctionRefBase::operator()(const GASFnCall &fn) const
{
    Invoke(fn);
}

bool GASFunctionRefBase::operator==(const GASFunctionRefBase &other) const
{
    return Function == other.Function;
}

// From src/ThirdParty_Scaleform/0x00981090_FUN_00981090.cpp
// FUNCTION: 0x00981090
void GASCFunctionObject::Invoke(const GASFnCall &fn, GASLocalFrame *localFrame, const char *pmethodName) throw()
{
    if (pFunction)
    {
        GASObjectInterface *pthis = fn.ThisPtr;
        if (pthis && pthis->IsSuper())
        {
            GASSuperObject &super = static_cast<GASSuperObject &>(*pthis);
            GASFnCall fnCall(fn.Result, super.GetRealThis(), fn.Env, fn.NArgs, fn.FirstArgBottomIndex);
            pFunction(fnCall);
            super.ResetAltProto();
        }
        else
            pFunction(fn);
    }
}

bool GASFunctionRefBase::operator!=(const GASFunctionRefBase &other) const
{
    return Function != other.Function;
}

// From src/ThirdParty_Scaleform/0x00981120_FUN_00981120.cpp
// FUNCTION: 0x00981120
GFxASCharacter *GASAsFunctionObject::GetTargetCharacter() throw()
{
    GPtr<GFxMovieRoot> proot = pRoot;
    if (proot)
        return TargetHandle->ResolveCharacter(proot);
    return 0;
}

// FUNCTION: 0x009811A0
GASEnvironment *GASAsFunctionObject::GetEnvironment(const GASFnCall &fn, GPtr<GFxASCharacter> *ptargetCh) throw()
{
    GPtr<GFxASCharacter> ptarget = GetTargetCharacter();
    GASEnvironment *penv = 0;
    if (ptarget)
        penv = ptarget->GetASEnvironment();
    if (ptargetCh)
        *ptargetCh = ptarget;
    if (!penv)
        penv = fn.Env;
    return penv;
}

// FUNCTION: 0x00981220
void GASFunctionProto::Call(const GASFnCall &fn)
{
    GPtr<GASObject> objectHolder;
    GPtr<GFxASCharacter> charHolder;
    GASObjectInterface *pthis = NULL;
    int nArgs = 0;
    fn.Result->SetUndefined();
    if (fn.NArgs >= 1)
    {
        pthis = fn.Arg(0).ToObjectInterface(fn.Env);
        if (pthis)
        {
            if (pthis->IsASCharacter())
                charHolder = pthis->ToASCharacter();
            else
                objectHolder = static_cast<GASObject *>(pthis);
        }
    }
    if (fn.NArgs >= 2)
        nArgs = fn.NArgs - 1;
    GASValue result;
    if (!fn.ThisFunctionRef.IsNull())
    {
        fn.ThisFunctionRef.Invoke(GASFnCall(&result, pthis, fn.Env, nArgs, fn.Env->GetTopIndex() - 4));
    }
    else
    {
        GPtr<GASFunctionObject> func = static_cast<GASFunctionObject *>(fn.ThisPtr);
        func->Invoke(GASFnCall(&result, pthis, fn.Env, nArgs, fn.Env->GetTopIndex() - 4), NULL);
    }
    *fn.Result = result;
}

// FUNCTION: 0x00981420 GASPagedStack<GPtr<GASFunctionObject> >::PushPage

// === FROM GASAsFunctionObject.cpp ===

// From src/ThirdParty_Scaleform/0x009811A0_FUN_009811A0.cpp

// From src/ThirdParty_Scaleform/0x00981490_FUN_00981490.cpp
// FUNCTION: 0x00981490
void GASEnvironment::AddFrameBarrier()
{
    LocalFrames.push_back(0);
}

// From src/ThirdParty_Scaleform/0x009814D0_FUN_009814D0.cpp
// FUNCTION: 0x009814D0
void GASEnvironment::CallPush(const GASFunctionObject *funcObjArg)
{
    CallStack.Push(GPtr<GASFunctionObject>(const_cast<GASFunctionObject *>(funcObjArg)));
}

// FUNCTION: 0x00981530
void GASFunctionProto::Apply(const GASFnCall &fn)
{
    GPtr<GASObject> objHolder;
    GPtr<GFxASCharacter> charHolder;
    GASObjectInterface *pthis = 0;
    int nargs = 0;

    fn.Result->SetUndefined();

    GPtr<GASArrayObject> pargs;
    if (fn.NArgs >= 1)
    {
        pthis = fn.Arg(0).ToObjectInterface(fn.Env);
        if (pthis)
        {
            if (pthis->IsASCharacter())
                charHolder = pthis->ToASCharacter();
            else
                objHolder = static_cast<GASObject *>(pthis);
        }
    }
    if (fn.NArgs >= 2)
    {
        GASObject *pobj = fn.Arg(1).ToObject(fn.Env);
        if (pobj && pobj->GetObjectType() == GASObjectInterface::Object_Array)
        {
            pargs = (GASArrayObject *)pobj;
            nargs = pargs->GetSize();
            if (nargs > 0)
            {
                for (int i = nargs - 1; i >= 0; --i)
                {
                    fn.Env->Push(*pargs->GetElementPtr(i));
                }
            }
        }
    }

    GASValue result;
    if (!fn.ThisFunctionRef.IsNull())
    {
        fn.ThisFunctionRef.Invoke(GASFnCall(&result, pthis, fn.Env, nargs, fn.Env->GetTopIndex()));
    }
    else
    {
        GPtr<GASFunctionObject> func = static_cast<GASFunctionObject *>(fn.ThisPtr);
        func->Invoke(GASFnCall(&result, pthis, fn.Env, nargs, fn.Env->GetTopIndex()), 0);
    }
    if (nargs > 0)
        fn.Env->Drop(nargs);

    *fn.Result = result;
}

// From src/ThirdParty_Scaleform/0x009817E0_FUN_009817E0.cpp
// FUNCTION: 0x009817E0
GASFunctionObject::GASFunctionObject(GASStringContext *psc) : GASObject((GASStringContext *)0)
{
}

// FUNCTION: 0x00981810
GASFunctionObject::~GASFunctionObject()
{
}

// FUNCTION: 0x00981860
GASCFunctionObject::GASCFunctionObject(GASStringContext *psc) : GASFunctionObject(0), pFunction(0)
{
}

// === FROM GASFunctionProto.cpp ===

extern const GASNameFunction g_gasFunctionProtoFunctionTable[] = {
    {"apply", &GASFunctionProto::Apply}, {"call", &GASFunctionProto::Call}, {0, 0}};

// FUNCTION: 0x00981890
GASCFunctionObject::GASCFunctionObject(GASStringContext *psc, GASObject *pprototype, GASCFunctionPtr func) throw()
    : GASFunctionObject(0), pFunction(func)
{
    GASObject::Set__proto__(psc, 0);
}

// FUNCTION: 0x00981920
GASCFunctionObject::GASCFunctionObject(GASCFunctionPtr func) : GASFunctionObject(0), pFunction(func)
{
}

// FUNCTION: 0x00981950
GASCFunctionObject::~GASCFunctionObject()
{
}

// From src/ThirdParty_Scaleform/0x00981970_FUN_00981970.cpp
// FUNCTION: 0x00981970
GASAsFunctionObject::GASAsFunctionObject(GASEnvironment *penv, GASActionBuffer *ab, int start, int length,
                                         const GTL::garray<GASWithStackEntry> &withStack, int execType) throw()
    : GASFunctionObject(0), pActionBuffer(ab), WithStack(withStack), StartPc(start), Length(length),
      Args(GASAsFunctionObject::ArgSpec(0, penv->GetBuiltin(GASBuiltin_empty_))), Function2Flags(0),
      ExecType((UByte)execType), LocalRegisterCount(0)
{
    if (execType != GASActionBuffer::Exec_Event)
    {
        GFxASCharacter *ptarget = penv->GetTarget();
        TargetHandle = ptarget->GetCharacterHandle();
        pRoot = ptarget->GetMovieRoot();
    }
}

// From src/ThirdParty_Scaleform/0x00981AA0_FUN_00981AA0.cpp
// FUNCTION: 0x00981AA0
inline GASObject *GASAsFunctionObject::CreateNewObject(GASEnvironment *penv) const throw()
{
    return new GASObject(penv);
}

// Members release themselves: the argument specs, the with-stack, the action
// buffer, the target handle and the root reference, in that order (implicitly
// generated destructor, emitted via GASAsFunctionObject's vftable).
// FUNCTION: 0x00981AE0 GASAsFunctionObject::~GASAsFunctionObject

static __forceinline int MinInt(int a, int b)
{
    return a < b ? a : b;
}

// FUNCTION: 0x00981B70
inline void GASAsFunctionObject::Invoke(const GASFnCall &fn, GASLocalFrame *localFrame, const char *pmethodName) throw()
{
    GPtr<GFxASCharacter> targetCh;
    GPtr<GFxASCharacter> prevTarget;
    GASEnvironment *penv = GetEnvironment(fn, &targetCh);
    if (penv)
        penv->CallPush(this);

    int localFrameTop = penv->GetLocalFrameTop();
    GASObjectInterface *pthisPtr = fn.ThisPtr;

    GPtr<GASLocalFrame> curLocalFrame;
    if (ExecType == GASActionBuffer::Exec_Function2 || ExecType == GASActionBuffer::Exec_Function)
    {
        curLocalFrame = penv->CreateNewLocalFrame();
        curLocalFrame->PrevFrame = localFrame;
    }
    else
    {
        penv->AddFrameBarrier();
    }

    GPtr<GFxASCharacter> pthisChar;
    GPtr<GASObject> pthisObj;
    GASObjectInterface *origThis = pthisPtr;
    if (pthisPtr)
    {
        if (pthisPtr->IsASCharacter())
            pthisChar = pthisPtr->ToASCharacter();
        else if (pthisPtr->IsASObject())
            pthisObj = pthisPtr->ToASObject();
        if (pthisPtr->IsSuper())
            pthisPtr = static_cast<GASSuperObject *>(pthisPtr)->GetRealThis();
    }

    if (ExecType != GASActionBuffer::Exec_Function2)
    {
        int version = penv->GetVersion();
        if (pthisPtr)
        {
            GASValue thisVal;
            thisVal.SetAsObjectInterface(pthisPtr);
            penv->AddLocal(penv->GetBuiltin(GASBuiltin_this), thisVal);
        }

        if (version >= 6)
        {
            if (curLocalFrame)
                curLocalFrame->SuperThis = origThis;
            else
                goto skipFrame;
        }
        if (curLocalFrame && fn.Env && version >= 5)
        {
            if (penv != fn.Env)
                prevTarget = fn.Env->GetTarget();
            curLocalFrame->CallEnv = fn.Env;
            curLocalFrame->CallNArgs = fn.NArgs;
            curLocalFrame->CallFirstArgBottomIndex = fn.FirstArgBottomIndex;
            curLocalFrame->CallValue0 = penv->CallTop(0);
            curLocalFrame->CallValue1 = penv->CallTop(1);
        }
    skipFrame:
        int n = MinInt(fn.NArgs, (int)Args.size());
        int i = 0;
        for (; i < n; ++i)
            penv->AddLocal(Args[i].Name, fn.Arg(i));
        int count = (int)Args.size();
        for (; i < count; ++i)
            penv->AddLocal(Args[i].Name, GASValue());
    }
    else
    {
        penv->AddLocalRegisters(LocalRegisterCount);

        int n = MinInt(fn.NArgs, (int)Args.size());
        int i = 0;
        for (; i < n; ++i)
        {
            const ArgSpec &arg = Args[i];
            int reg = arg.Register;
            const GASValue &v = fn.Arg(i);
            if (!reg)
                penv->AddLocal(arg.Name, v);
            else
                *penv->LocalRegisterPtr(reg) = v;
        }
        int count = (int)Args.size();
        for (; i < count; ++i)
        {
            if (Args[i].Register == 0)
                penv->AddLocal(Args[i].Name, GASValue());
        }

        GPtr<GASSuperObject> superObj;
        if ((Function2Flags & 0x10) || !(Function2Flags & 0x20))
        {
            GPtr<GASObject> proto = origThis->Get__proto__();
            if (proto)
            {
                if (pmethodName)
                {
                    GPtr<GASObject> owner = proto->FindOwner(penv->GetSC(), penv->CreateString(pmethodName));
                    if (owner)
                        proto = owner;
                }
                GASFunctionRef ctor = proto->Get__constructor__(penv->GetSC());
                superObj = *new GASSuperObject(proto->Get__proto__(), pthisPtr, ctor);
            }
        }

        UInt currentReg = 1;
        if (Function2Flags & 1)
        {
            if (pthisPtr)
                penv->LocalRegisterPtr(1)->SetAsObjectInterface(pthisPtr);
            else
                penv->LocalRegisterPtr(1)->SetUndefined();
            currentReg = 2;
        }
        if (!(Function2Flags & 2))
        {
            GASValue thisVal;
            if (pthisPtr)
                thisVal.SetAsObjectInterface(pthisPtr);
            penv->AddLocal(penv->GetBuiltin(GASBuiltin_this), thisVal);
        }

        GPtr<GASArrayObject> argsArray;
        if ((Function2Flags & 4) || !(Function2Flags & 8))
        {
            argsArray = *new GASArrayObject(penv);
            argsArray->Resize(fn.NArgs);
            for (int j = 0; j < fn.NArgs; ++j)
                argsArray->SetElement(j, fn.Arg(j));
        }
        if (Function2Flags & 4)
        {
            penv->LocalRegisterPtr(currentReg)->SetAsObject(argsArray);
            ++currentReg;
        }
        if (!(Function2Flags & 8))
        {
            penv->AddLocal(penv->GetBuiltin(GASBuiltin_arguments), GASValue(argsArray.GetPtr()));
            argsArray->SetMemberRaw(penv->GetSC(), penv->GetBuiltin(GASBuiltin_callee), penv->CallTop(0),
                                    GASPropFlags(7));
            argsArray->SetMemberRaw(penv->GetSC(), penv->GetBuiltin(GASBuiltin_caller), penv->CallTop(1),
                                    GASPropFlags(7));
        }

        if (Function2Flags & 0x10)
        {
            penv->LocalRegisterPtr(currentReg)->SetAsObject(superObj);
            ++currentReg;
        }
        if (!(Function2Flags & 0x20))
        {
            GASValue superVal;
            superVal.SetAsObject(superObj);
            penv->AddLocal(penv->GetBuiltin(GASBuiltin_super), superVal);
        }
        if (Function2Flags & 0x40)
        {
            penv->LocalRegisterPtr(currentReg)->SetAsCharacter(penv->GetTarget()->GetASRootMovie());
            ++currentReg;
        }
        if (Function2Flags & 0x80)
        {
            GASValue parentVal;
            penv->GetVariable(penv->GetBuiltin(GASBuiltin__parent), &parentVal);
            *penv->LocalRegisterPtr(currentReg) = parentVal;
            ++currentReg;
        }
        if (Function2Flags & 0x100)
        {
            penv->LocalRegisterPtr(currentReg)->SetAsObject(penv->GetGC()->pGlobal);
        }
    }

    pActionBuffer->Execute(penv, StartPc, Length, fn.Result, WithStack, (GASActionBuffer::ExecuteType)ExecType);

    struct SuperLayout : public GASObject
    {
        GPtr<GASObject> SuperProto;
        GPtr<GASObject> SavedProto;
        __forceinline void Reset()
        {
            SuperProto = SavedProto;
            SavedProto = NULL;
            pProto = SuperProto;
        }
    };
    if (origThis && origThis->IsSuper() &&
        static_cast<SuperLayout *>(static_cast<GASObject *>(static_cast<GASSuperObject *>(origThis)))->SavedProto)
    {
        static_cast<SuperLayout *>(static_cast<GASObject *>(static_cast<GASSuperObject *>(origThis)))->Reset();
    }

    if (ExecType != GASActionBuffer::Exec_Function2 || !(Function2Flags & 2))
        penv->SetLocal(penv->GetBuiltin(GASBuiltin_this), GASValue());
    if (ExecType != GASActionBuffer::Exec_Function2 || !(Function2Flags & 0x20))
        penv->SetLocal(penv->GetBuiltin(GASBuiltin_super), GASValue());

    if (curLocalFrame)
        curLocalFrame->ReleaseFramesForLocalFuncs();
    penv->SetLocalFrameTop(localFrameTop);
    if (ExecType == GASActionBuffer::Exec_Function2)
        penv->DropLocalRegisters(LocalRegisterCount);
    penv->CallPop();
}

// FUNCTION: 0x00982560
void GASFunctionCtorFunction::GlobalCtor(const GASFnCall &fn)
{
    GPtr<GASCFunctionObject> obj = *new GASCFunctionObject(fn.Env);
    fn.Result->SetAsObject(obj);
}

// FUNCTION: 0x009825B0
GASFunctionCtorFunction::GASFunctionCtorFunction(GASStringContext *) : GASCFunctionObject(GlobalCtor)
{
}

// === FROM GASFunctionCtorFunction.cpp ===

// Calls Init(GASFunctionObject &) above with this unit's knowledge of its registers.
// FUNCTION: 0x009825D0 GASPrototype<GASObject,GASEnvironment>::InitFunctionMembers
template void GASPrototype<GASObject, GASEnvironment>::InitFunctionMembers(GASStringContext *, const GASNameFunction *,
                                                                           GASObject *);

// FUNCTION: 0x009826E0 GASPrototype<GASObject,GASEnvironment>::GASPrototype

// FUNCTION: 0x009827C0 GASPrototype<GASObject,GASEnvironment>::~GASPrototype
template GASPrototype<GASObject, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x00982850 GASFunctionCtorFunction::CreateNewObject

// === FROM GASSuperObject.cpp ===

// FUNCTION: 0x009828C0
GASFunctionProto::GASFunctionProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor,
                                   bool initFuncs)
    : GASPrototype<GASObject>(psc, prototype, constructor)
{
    if (initFuncs)
        InitFunctionMembers(psc, g_gasFunctionProtoFunctionTable, prototype);
}
