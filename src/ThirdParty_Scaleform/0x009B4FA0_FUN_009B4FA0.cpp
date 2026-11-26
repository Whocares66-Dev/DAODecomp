// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
#include "gfx/GFxStringObject.h"
#include "gfx/GFxArray.h"
#include "gfx/GUTF8Util.h"

// FUNCTION: 0x009B4FA0
GPtr<GASArrayObject> GASStringProto::StringSplit(GASEnvironment* penv, const GASString& str,
                                                 const char* delimiters, int limit)
{
    GPtr<GASArrayObject> retVal = *static_cast<GASArrayObject*>(
        penv->OperatorNew(penv->GetGC()->pGlobal, penv->GetBuiltin(GASBuiltin_Array)));

    const char* search = str.ToCStr();

    if (limit < 0)
        limit = 0;

    if (delimiters == NULL)
    {
        retVal->PushBack(GASValue(str));
    }
    else if (*delimiters == 0)
    {
        GFxString tmpStr;
        UInt32 c;
        while ((c = GUTF8Util::DecodeNextChar(&search)) != 0)
        {
            tmpStr.Clear();
            tmpStr.AppendChar(c);
            retVal->PushBack(GASValue(penv->GetSC()->CreateString(tmpStr)));
        }
    }
    else
    {
        int count = 0;
        const char* pstr = search;
        const char* pfound;
        UInt32 c1, c2;
        do
        {
            pfound = search;
            const char* pdel = delimiters;
            const char* pnext = 0;
            const char* pprev;
            do
            {
                pprev = search;
                c1 = GUTF8Util::DecodeNextChar(&search);
                c2 = GUTF8Util::DecodeNextChar(&pdel);
                if (!pnext)
                    pnext = search;
                if (!c1 || !c2)
                    break;
                if (c1 != c2)
                {
                    search = pnext;
                    break;
                }
            } while (1);

            if (c2 == 0)
            {
                if (count >= limit)
                    break;
                retVal->PushBack(GASValue(CreateStringFromCStr(penv->GetSC(), pstr, pfound)));
                ++count;
                pstr = pprev;
                search = pprev;
            }
        } while (c1 != 0);

        if (count < limit)
        {
            if (c2 == 0)
                retVal->PushBack(GASValue(CreateStringFromCStr(penv->GetSC(), pstr, pfound)));
            else
                retVal->PushBack(GASValue(CreateStringFromCStr(penv->GetSC(), pstr)));
        }
    }
    return retVal;
}
