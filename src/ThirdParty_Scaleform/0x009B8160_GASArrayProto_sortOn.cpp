// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxArray.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxLog.h"
#include "gfx/GContainers.h"

template<> void GASArrayObject::Sort<GASArraySortOnFunctor>(GASArraySortOnFunctor& sf);

GASArraySortOnFunctor::GASArraySortOnFunctor(GASObjectInterface* pThis,
    const GTL::garray_cc<GASString>& fieldArray,
    const GTL::garray<int>& flagsArray,
    GASEnvironment* env,
    const GFxLog* log)
    : This(pThis), FieldArray(&fieldArray), Env(env), LogPtr(log)
{
    FunctorArray.resize(flagsArray.size());
    for (UPInt i = 0; i < FunctorArray.size(); ++i)
    {
        FunctorArray[i] = GASArraySortFunctor(pThis, flagsArray[i], GASFunctionRef(), env, log);
    }
}

inline GPtr<GASObject> GASEnvironment::OperatorNew(const GASString &className, int nargs, int argsTopOff)
{
    return *OperatorNew(GetGC()->pGlobal, className, nargs, argsTopOff);
}

// FUNCTION: 0x009B8160
void GASArrayProto::sortOn(const GASFnCall& fn)
{
    CHECK_THIS_PTR(fn, Array, "Array");
    GASArrayObject* pThis = (GASArrayObject*) fn.ThisPtr;
    GASSERT(pThis);

    GTL::garray_cc<GASString> fieldNames(fn.Env->GetBuiltin(GASBuiltin_empty_));
    GTL::garray<int> flagsArray;
    int flags = 0;

    if (fn.NArgs == 0)
    {
        fn.Result->SetUndefined();
        return;
    }

    GASString undefStr = fn.Env->GetBuiltin(GASBuiltin_undefined_);
    if (fn.NArgs >= 1)
    {
        GASObject* pObj = fn.Arg(0).ToObject(fn.Env);
        if (pObj && pObj->GetObjectType() == Object_Array)
        {
            GASArrayObject* pFieldArray = static_cast<GASArrayObject*>(pObj);
            for (int i = 0; i < pFieldArray->GetSize(); ++i)
            {
                GASValue* pVal = pFieldArray->GetElementPtr(i);
                fieldNames.push_back(pVal ? pVal->ToString(fn.Env) : undefStr);
            }
        }
        else
        {
            fieldNames.push_back(fn.Arg(0).ToString(fn.Env));
        }
    }

    for (int i = 0; i < (int)fieldNames.size(); ++i)
    {
        flagsArray.push_back(0);
    }

    if (fn.NArgs >= 2)
    {
        GASObject* pObj = fn.Arg(1).ToObject(fn.Env);
        if (pObj && pObj->GetObjectType() == Object_Array)
        {
            GASArrayObject* pFlagsArray = static_cast<GASArrayObject*>(pObj);
            for (int i = 0; i < pFlagsArray->GetSize() && i < (int)fieldNames.size(); ++i)
            {
                GASValue* pVal = pFlagsArray->GetElementPtr(i);
                if (pVal)
                    flagsArray[i] = (int)pVal->ToNumber(fn.Env);
            }
        }
        else
        {
            flags = (int)fn.Arg(1).ToNumber(fn.Env);
            for (int i = 0; i < (int)fieldNames.size(); ++i)
            {
                flagsArray[i] = flags;
            }
        }
    }

    GPtr<GASObject> pNewObj = fn.Env->OperatorNew(fn.Env->GetBuiltin(GASBuiltin_Array));
    if (pNewObj)
    {
        GASArrayObject* pNewArray = static_cast<GASArrayObject*>(pNewObj.GetPtr());
        pNewArray->ShallowCopyFrom(*pThis);
        GASArraySortOnFunctor sf(pNewArray, fieldNames, flagsArray, fn.Env, pThis->GetLogPtr());
        pNewArray->Sort(sf);

        if (flags & GASArrayObject::SortFlags_UniqueSort)
        {
            for (int i = 1; i < pNewArray->GetSize(); ++i)
            {
                if (sf.Compare(pNewArray->GetElementPtr(i - 1), pNewArray->GetElementPtr(i)) == 0)
                {
                    fn.Result->SetInt(0);
                    return;
                }
            }
        }

        if (flags & GASArrayObject::SortFlags_ReturnIndexedArray)
        {
            pNewArray->MakeDeepCopy();
            fn.Result->SetAsObject(pNewArray);
        }
        else
        {
            pThis->ShallowCopyFrom(*pNewArray);
            pNewArray->DetachAll();
            fn.Result->SetAsObject(pThis);
        }
    }
}
