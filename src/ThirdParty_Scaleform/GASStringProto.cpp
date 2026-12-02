// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStringObject.h"
#include "gfx/GFxNumber.h"
#include "gfx/GUTF8Util.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxArray.h"

template <> GASPrototype<GASStringObject>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);
template <>
void GASPrototype<GASStringObject>::InitFunctionMembers(GASStringContext *, const GASNameFunction *, GASObject *);
extern const GASNameFunction DAT_00C1A8C0[];

// FUNCTION: 0x009B42F0
void GASStringProto::StringCharCodeAt(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    GASStringObject *object = static_cast<GASStringObject *>(fn.ThisPtr);
    const GASString &text = object->GetString();
    int index;
    if (fn.NArgs >= 1 && (index = (int)fn.Arg(0).ToNumber(fn.Env)) >= 0 && index < (int)text.GetLength())
        fn.Result->SetNumber((GASNumber)text.GetCharAt(index));
    else
        fn.Result->SetNumber(GASNumberUtil::NaN());
}

// FUNCTION: 0x009B43B0
void GASStringProto::StringIndexOf(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    GASStringObject *object = static_cast<GASStringObject *>(fn.ThisPtr);
    if (fn.NArgs < 1)
    {
        fn.Result->SetNumber(-1);
        return;
    }

    GASString needle(fn.Arg(0).ToString(fn.Env));
    if (needle.GetLength() == 0)
    {
        fn.Result->SetNumber(0);
        return;
    }

    const char *search = needle.ToCStr();
    const char *text = object->GetString().ToCStr();
    int start = 0;
    if (fn.NArgs > 1)
        start = (int)fn.Arg(1).ToNumber(fn.Env);

    UInt32 first = GUTF8Util::DecodeNextChar(&search);
    int index = 0;
    UInt32 ch;
    while ((ch = GUTF8Util::DecodeNextChar(&text)) != 0)
    {
        if (index >= start && ch == first)
        {
            const char *textTail = text;
            const char *searchTail = search;
            UInt32 x = GUTF8Util::DecodeNextChar(&textTail);
            UInt32 y = GUTF8Util::DecodeNextChar(&searchTail);
            while (x != 0 && y != 0 && x == y)
            {
                x = GUTF8Util::DecodeNextChar(&textTail);
                y = GUTF8Util::DecodeNextChar(&searchTail);
            }
            if (y == 0)
            {
                fn.Result->SetInt(index);
                return;
            }
            if (x == 0)
            {
                fn.Result->SetInt(-1);
                return;
            }
        }
        ++index;
    }
    GASValue *result = fn.Result;
    if (result->GetType() >= GASValue::STRING)
        result->DropRefs();
    result->T.Type = GASValue::NUMBER;
    result->NV.NumberValue = -1;
}

// FUNCTION: 0x009B4590
void GASStringProto::StringLastIndexOf(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    GASStringObject *pthis = (GASStringObject *)fn.ThisPtr;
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

    const char *pstr = str.ToCStr();
    const char *psearch = search.ToCStr();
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
            const char *pstr2 = pstr;
            const char *psearch2 = psearch;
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

// FUNCTION: 0x009B4870
void GASStringProto::StringSubstr(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    GASStringObject *object = static_cast<GASStringObject *>(fn.ThisPtr);
    int start = 0;
    int length = -1;
    if (fn.NArgs >= 1)
    {
        start = (int)fn.Arg(0).ToNumber(fn.Env);
        if (start < 0)
            start += object->GetString().GetLength();
    }
    if (fn.NArgs >= 2)
    {
        length = (int)fn.Arg(1).ToNumber(fn.Env);
        if (length < 0)
            length = 0;
    }
    fn.Result->SetString(StringSubstring(object->GetString(), start, length));
}

// FUNCTION: 0x009B4950
void GASStringProto::StringToLowerCase(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    GASStringObject *object = static_cast<GASStringObject *>(fn.ThisPtr);
    fn.Result->SetString(object->GetString().ToLower());
}

// FUNCTION: 0x009B49D0
void GASStringProto::StringToString(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    const GASStringObject *object = static_cast<const GASStringObject *>(fn.ThisPtr);
    fn.Result->SetString(object->GetString());
}

// FUNCTION: 0x009B4A30
void GASStringProto::StringToUpperCase(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    GASStringObject *object = static_cast<GASStringObject *>(fn.ThisPtr);
    fn.Result->SetString(object->GetString().ToUpper());
}

// FUNCTION: 0x009B4C60
void GASStringProto::StringCharAt(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    GASStringObject *object = static_cast<GASStringObject *>(fn.ThisPtr);
    const GASString &text = object->GetString();
    GASString ch = fn.Env->GetBuiltin(GASBuiltin_empty_);
    int index = (int)fn.Arg(0).ToNumber(fn.Env);
    if (index >= 0 && index < (int)text.GetLength())
        ch = ch.AppendChar(text.GetCharAt(index));
    fn.Result->SetString(ch);
}

// FUNCTION: 0x009B4D70
void GASStringProto::StringConcat(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    GASStringObject *object = static_cast<GASStringObject *>(fn.ThisPtr);
    const GASString &text = object->GetString();
    GFxString result(text.ToCStr(), text.GetSize());
    for (int i = 0; i < fn.NArgs; ++i)
    {
        GASString value = fn.Arg(i).ToString(fn.Env);
        result += value.ToCStr();
    }
    fn.Result->SetString(fn.Env->CreateString(result));
}

// FUNCTION: 0x009B4E80
void GASStringProto::StringSlice(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    GASStringObject *object = static_cast<GASStringObject *>(fn.ThisPtr);
    int start = 0;
    int length = -1;
    if (fn.NArgs >= 1)
    {
        start = (int)fn.Arg(0).ToNumber(fn.Env);
        if (start < 0)
            start += object->GetString().GetLength();
    }
    if (fn.NArgs >= 2)
    {
        int end = (int)fn.Arg(1).ToNumber(fn.Env);
        if (end < 0)
            end += object->GetString().GetLength();
        if (end < start)
        {
            fn.Result->SetString(fn.Env->GetBuiltin(GASBuiltin_empty_));
            return;
        }
        length = end - start;
    }
    fn.Result->SetString(StringSubstring(object->GetString(), start, length));
}

// FUNCTION: 0x009B4FA0
GPtr<GASArrayObject> GASStringProto::StringSplit(GASEnvironment *penv, const GASString &str, const char *delimiters,
                                                 int limit)
{
    GPtr<GASArrayObject> retVal =
        *static_cast<GASArrayObject *>(penv->OperatorNew(penv->GetGC()->pGlobal, penv->GetBuiltin(GASBuiltin_Array)));

    const char *search = str.ToCStr();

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
        const char *pstr = search;
        const char *pfound;
        UInt32 c1, c2;
        do
        {
            pfound = search;
            const char *pdel = delimiters;
            const char *pnext = 0;
            const char *pprev;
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

// FUNCTION: 0x009B52A0
void GASStringProto::StringSubstring(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    GASStringObject *object = static_cast<GASStringObject *>(fn.ThisPtr);
    int start = 0;
    int end = -1;
    if (fn.NArgs >= 1)
        start = (int)fn.Arg(0).ToNumber(fn.Env);
    if (fn.NArgs >= 2)
    {
        end = (int)fn.Arg(1).ToNumber(fn.Env);
        if (end < start)
        {
            if (start >= (int)object->GetString().GetLength())
            {
                fn.Result->SetString(fn.Env->GetBuiltin(GASBuiltin_empty_));
                return;
            }
            int oldStart = start;
            start = end;
            end = oldStart;
        }
        if (start < 0)
            start = 0;
        end -= start;
    }
    fn.Result->SetString(StringSubstring(object->GetString(), start, end));
}

// FUNCTION: 0x009B5530
void GASStringProto::StringSplit(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    const GASStringObject *object = static_cast<const GASStringObject *>(fn.ThisPtr);
    const char *delimiters = 0;
    GASString separator = fn.Env->GetBuiltin(GASBuiltin_empty_);
    if (fn.NArgs >= 1)
    {
        separator = fn.Arg(0).ToString(fn.Env);
        delimiters = separator.ToCStr();
    }
    int limit = 0x3fffffff;
    if (fn.NArgs >= 2)
    {
        limit = (int)fn.Arg(1).ToNumber(fn.Env);
        if (limit < 0)
            limit = 0;
    }
    GPtr<GASArrayObject> result = StringSplit(fn.Env, object->GetString(), delimiters, limit);
    fn.Result->SetAsObject(result);
}

// FUNCTION: 0x009B5A60
GASStringProto::GASStringProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASStringObject>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, DAT_00C1A8C0, prototype);
}

// FUNCTION: 0x009B4790
GASString GASStringProto::StringSubstring(const GASString &str, int start, int length)
{
    if (length == 0)
        return str.GetManager()->CreateEmptyString();
    if (start < 0)
        start = 0;
    int strLength = (int)str.GetLength();
    if (start >= strLength)
        return str.GetManager()->CreateEmptyString();
    if (length < 0 || start + length > strLength)
        length = strLength - start;
    return str.Substring(start, start + length);
}

// FUNCTION: 0x009B4810
GASString GASStringProto::CreateStringFromCStr(GASStringContext *psc, const char *start, const char *end)
{
    int len = !end ? (int)strlen(start) : (int)(end - start);
    if (len > 0)
        return psc->CreateString(start, len);
    return psc->GetBuiltin(GASBuiltin_empty_);
}

const GASNameFunction DAT_00C1A8C0[] = {{"charAt", &GASStringProto::StringCharAt},
                                        {"charCodeAt", &GASStringProto::StringCharCodeAt},
                                        {"concat", &GASStringProto::StringConcat},
                                        {"indexOf", &GASStringProto::StringIndexOf},
                                        {"lastIndexOf", &GASStringProto::StringLastIndexOf},
                                        {"slice", &GASStringProto::StringSlice},
                                        {"split", &GASStringProto::StringSplit},
                                        {"substr", &GASStringProto::StringSubstr},
                                        {"substring", &GASStringProto::StringSubstring},
                                        {"toLowerCase", &GASStringProto::StringToLowerCase},
                                        {"toString", &GASStringProto::StringToString},
                                        {"toUpperCase", &GASStringProto::StringToUpperCase},
                                        {"valueOf", &GASStringProto::StringToString},
                                        {0, 0}};
