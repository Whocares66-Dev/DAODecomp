// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxValue.h"
#include "gfx/GFxStringObject.h"
#include "gfx/GUTF8Util.h"

// FUNCTION: 0x009B4590
void GASStringProto::StringLastIndexOf(const GASFnCall& fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    GASStringObject* pthis = (GASStringObject*)fn.ThisPtr;
    GASSERT(pthis);

    if (fn.NArgs < 1)
    {
        fn.Result->SetNumber(-1);
        return;
    }

    GASString str(pthis->GetString());
    GASString search(fn.Arg(0).ToString(fn.Env));

    if (search.GetLength() == 0)
    {
        fn.Result->SetNumber((GASNumber)str.GetLength());
        return;
    }

    const char* pstr = str.ToCStr();
    const char* psearch = search.ToCStr();
    int startIndex = 0x7FFFFFF;
    if (fn.NArgs > 1)
    {
        startIndex = (int)fn.Arg(1).ToNumber(fn.Env);
    }

    UInt32 firstChar = GUTF8Util::DecodeNextChar(&psearch);
    int lastFound = -1;
    int index = 0;

    UInt32 ch;
    while ((ch = GUTF8Util::DecodeNextChar(&pstr)) != 0)
    {
        if (index <= startIndex && ch == firstChar)
        {
            const char* pstr2 = pstr;
            const char* psearch2 = psearch;
            UInt32 c1 = GUTF8Util::DecodeNextChar(&pstr2);
            UInt32 c2 = GUTF8Util::DecodeNextChar(&psearch2);
            while (c1 != 0 && c2 != 0 && c1 == c2)
            {
                c1 = GUTF8Util::DecodeNextChar(&pstr2);
                c2 = GUTF8Util::DecodeNextChar(&psearch2);
            }
            if (c2 == 0)
                lastFound = index;
            if (c1 == 0)
                break;
        }
        index++;
    }
    fn.Result->SetInt(lastFound);
}
