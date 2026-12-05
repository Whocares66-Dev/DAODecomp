// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxObjectProto.h"
#include "gfx/GFxFunction.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxValue.h"
#include "gfx/GFunctions.h"

// From src/ThirdParty_Scaleform/0x009811A0_FUN_009811A0.cpp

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
GASObject *GASAsFunctionObject::CreateNewObject(GASEnvironment *penv) const throw()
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
void GASAsFunctionObject::Invoke(const GASFnCall &fn, GASLocalFrame *localFrame, const char *pmethodName) throw()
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
