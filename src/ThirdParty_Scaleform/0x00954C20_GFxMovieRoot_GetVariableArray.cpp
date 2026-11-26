// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x00954C20
bool GFxMovieRoot::GetVariableArray(SetArrayType type, const char* ppathToVar,
    UInt index, void* pdata, UInt count)
{
    if (!pLevel0Movie)
        return false;

    GFxDoublePrecisionGuard dpg;
    GASEnvironment* penv = pLevel0Movie->GetASEnvironment();
    GASString path = penv->CreateString(ppathToVar);
    GASValue val;
    if (penv->GetVariable(path, &val) && val.IsObject())
    {
        GASObject* pobj = val.ToObject(penv);
        if (pobj && pobj->GetObjectType() == GASObjectInterface::Object_Array)
        {
            GASArrayObject* parr = (GASArrayObject*)pobj;
            pRetValHolder->ResetPos();
            pRetValHolder->ResizeStringArray(0);
            UInt sz = (UInt)parr->GetSize();
            switch (type)
            {
            case SA_Int:
                {
                    int* pvals = (int*)pdata;
                    for (UInt i = 0, n = GTL::gmin(sz, count); i < n; ++i)
                    {
                        GASValue* pval = parr->GetElementPtr(index + i);
                        if (pval)
                            pvals[i] = (int)pval->ToNumber(penv);
                        else
                            pvals[i] = 0;
                    }
                }
                break;
            case SA_Float:
                {
                    Float* pvals = (Float*)pdata;
                    for (UInt i = 0, n = GTL::gmin(sz, count); i < n; ++i)
                    {
                        GASValue* pval = parr->GetElementPtr(index + i);
                        if (pval)
                            pvals[i] = (Float)pval->ToNumber(penv);
                        else
                            pvals[i] = 0.0f;
                    }
                }
                break;
            case SA_Double:
                {
                    Double* pvals = (Double*)pdata;
                    for (UInt i = 0, n = GTL::gmin(sz, count); i < n; ++i)
                    {
                        GASValue* pval = parr->GetElementPtr(index + i);
                        if (pval)
                            pvals[i] = (Double)pval->ToNumber(penv);
                        else
                            pvals[i] = 0.0;
                    }
                }
                break;
            case SA_Value:
                {
                    GFxValue* pvals = (GFxValue*)pdata;
                    for (UInt i = 0, n = GTL::gmin(sz, count); i < n; ++i)
                    {
                        GASValue* pval = parr->GetElementPtr(index + i);
                        pvals[i].SetUndefined();
                        if (pval)
                            ASValue2GFxValue(penv, *pval, &pvals[i]);
                        else
                            pvals[i].SetUndefined();
                    }
                }
                break;
            case SA_String:
                {
                    const char** pvals = (const char**)pdata;
                    UInt n = GTL::gmin(sz, count);
                    pRetValHolder->ResizeStringArray(n);
                    for (UInt i = 0; i < n; ++i)
                    {
                        GASValue* pval = parr->GetElementPtr(index + i);
                        if (pval)
                        {
                            GASString str = pval->ToString(penv);
                            pvals[i] = str.ToCStr();
                            pRetValHolder->StringArray[pRetValHolder->StringArrayPos++] = str;
                        }
                        else
                            pvals[i] = 0;
                    }
                }
                break;
            case SA_StringW:
                {
                    const wchar_t** pvals = (const wchar_t**)pdata;
                    UInt bufSize = 0;
                    UInt n = GTL::gmin(sz, count);
                    pRetValHolder->ResizeStringArray(n);
                    for (UInt i = 0; i < sz; ++i)
                    {
                        GASValue* pval = parr->GetElementPtr(index + i);
                        if (pval)
                        {
                            GASString str = pval->ToString(penv);
                            pRetValHolder->StringArray[i] = str;
                            bufSize += str.GetLength() + 1;
                        }
                    }
                    wchar_t* pbuf = (wchar_t*)pRetValHolder->PreAllocateBuffer(bufSize * sizeof(wchar_t));
                    for (UInt i = 0; i < n; ++i)
                    {
                        const char* pstr = pRetValHolder->StringArray[i].ToCStr();
                        wchar_t* pdst = pbuf;
                        UInt32 ch;
                        while ((ch = GUTF8Util::DecodeNextChar(&pstr)) != 0)
                        {
                            *pbuf++ = (wchar_t)ch;
                        }
                        *pbuf++ = 0;
                        pvals[i] = pdst;
                    }
                    pRetValHolder->ResizeStringArray(0);
                }
                break;
            }
            return true;
        }
    }
    return false;
}
