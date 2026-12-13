// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStringObject.h"
#include "gfx/GFxNumber.h"
#include "gfx/GUTF8Util.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxArray.h"

extern const GASNameFunction g_gasStringFunctionTable[];

// FUNCTION: 0x009B41D0
const char *GASStringObject::GetTextValue(GASEnvironment *) const
{
    return Value.ToCStr();
}

// The length of the string unless the object carries a length member of its own.
// FUNCTION: 0x009B41E0
bool GASStringObject::GetMemberRaw(GASStringContext *psc, const GASString &name, GASValue *val)
{
    if (psc->GetBuiltin(GASBuiltin_length).CompareBuiltIn_CaseCheck(name, psc->IsCaseSensitive()))
    {
        if (!GASObject::GetMemberRaw(psc, name, val) || !val->IsSet())
            val->SetInt(Value.GetLength());
        return true;
    }
    if (GASObject::GetMemberRaw(psc, name, val))
        return true;
    return false;
}

// FUNCTION: 0x009B4280
void GASStringObject::SetValue(GASEnvironment *env, const GASValue &value)
{
    GASString text = value.ToString(env, -1);
    Value = text.ToCStr();
}

// FUNCTION: 0x009B42D0
GASValue GASStringObject::GetValue() const
{
    return GASValue(Value);
}

// String arguments truncate ToNumber directly. ToInt32 would map NaN and infinity to zero.
static inline int StringIndexArgument(const GASFnCall &fn, int argument)
{
    return static_cast<int>(fn.Arg(argument).ToNumber(fn.Env));
}

static inline GASStringObject *StringReceiver(const GASFnCall &fn)
{
    return static_cast<GASStringObject *>(fn.ThisPtr);
}

static inline int SignedLength(const GASString &text)
{
    return text.GetLength();
}

static inline void ReadRelativeIndex(const GASFnCall &fn, int argument, const GASStringObject *object, int &index)
{
    index = StringIndexArgument(fn, argument);
    if (index < 0)
        index += object->GetString().GetLength();
}

static inline void ClampStringCount(int &count)
{
    if (count < 0)
        count = 0;
}

// FUNCTION: 0x009B42F0
void GASStringProto::StringCharCodeAt(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    const GASString &text = StringReceiver(fn)->GetString();
    const int index = fn.NArgs >= 1 ? StringIndexArgument(fn, 0) : -1;
    if (index >= 0 && index < SignedLength(text))
        fn.Result->SetNumber(text.GetCharAt(index));
    else
        fn.Result->SetNumber(GASNumberUtil::NaN());
}

// FUNCTION: 0x009B43B0
void GASStringProto::StringIndexOf(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    const GASStringObject *object = StringReceiver(fn);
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

    const char *pattern = needle.ToCStr();
    const char *text = object->GetString().ToCStr();
    int start = 0;
    if (fn.NArgs > 1)
        start = StringIndexArgument(fn, 1);

    const UInt32 first = GUTF8Util::DecodeNextChar(&pattern);
    int index = 0;
    UInt32 ch;
    while ((ch = GUTF8Util::DecodeNextChar(&text)) != 0)
    {
        if (index >= start && ch == first)
        {
            const char *textTail = text;
            const char *patternTail = pattern;
            UInt32 textChar = GUTF8Util::DecodeNextChar(&textTail);
            UInt32 patternChar = GUTF8Util::DecodeNextChar(&patternTail);
            while (textChar != 0 && patternChar != 0 && textChar == patternChar)
            {
                textChar = GUTF8Util::DecodeNextChar(&textTail);
                patternChar = GUTF8Util::DecodeNextChar(&patternTail);
            }
            if (patternChar == 0)
            {
                fn.Result->SetInt(index);
                return;
            }
            if (textChar == 0)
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
    const GASStringObject *object = StringReceiver(fn);
    GASSERT(object);

    if (fn.NArgs < 1)
    {
        fn.Result->SetNumber(-1);
        return;
    }

    GASString value(object->GetString());
    GASString needle(fn.Arg(0).ToString(fn.Env));

    if (needle.GetLength() == 0)
    {
        fn.Result->SetNumber(value.GetLength());
        return;
    }

    const char *text = value.ToCStr();
    const char *pattern = needle.ToCStr();
    int start = 0x7FFFFFF;
    if (fn.NArgs > 1)
        start = StringIndexArgument(fn, 1);

    const UInt32 first = GUTF8Util::DecodeNextChar(&pattern);
    int lastFound = -1;
    int index = 0;

    UInt32 ch;
    while ((ch = GUTF8Util::DecodeNextChar(&text)) != 0)
    {
        if (index <= start && ch == first)
        {
            const char *textTail = text;
            const char *patternTail = pattern;
            UInt32 textChar = GUTF8Util::DecodeNextChar(&textTail);
            UInt32 patternChar = GUTF8Util::DecodeNextChar(&patternTail);
            while (textChar != 0 && patternChar != 0 && textChar == patternChar)
            {
                textChar = GUTF8Util::DecodeNextChar(&textTail);
                patternChar = GUTF8Util::DecodeNextChar(&patternTail);
            }
            if (patternChar == 0)
                lastFound = index;
            if (textChar == 0)
                break;
        }
        ++index;
    }
    fn.Result->SetInt(lastFound);
}

// FUNCTION: 0x009B4790
GASString GASStringProto::StringSubstring(const GASString &str, int start, int length)
{
    if (length == 0)
        return str.GetManager()->CreateEmptyString();
    if (start < 0)
        start = 0;
    const int strLength = SignedLength(str);
    if (start >= strLength)
        return str.GetManager()->CreateEmptyString();
    if (length < 0 || start + length > strLength)
        length = strLength - start;
    return str.Substring(start, start + length);
}

// FUNCTION: 0x009B4810
GASString GASStringProto::CreateStringFromCStr(GASStringContext *psc, const char *start, const char *end)
{
    const int len = end == 0 ? strlen(start) : end - start;
    if (len > 0)
        return psc->CreateString(start, len);
    return psc->GetBuiltin(GASBuiltin_empty_);
}

// FUNCTION: 0x009B4870
void GASStringProto::StringSubstr(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    const GASStringObject *object = StringReceiver(fn);
    int start = 0;
    int length = -1;
    if (fn.NArgs >= 1)
        ReadRelativeIndex(fn, 0, object, start);
    if (fn.NArgs >= 2)
    {
        length = StringIndexArgument(fn, 1);
        ClampStringCount(length);
    }
    fn.Result->SetString(StringSubstring(object->GetString(), start, length));
}

// FUNCTION: 0x009B4950
void GASStringProto::StringToLowerCase(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    fn.Result->SetString(StringReceiver(fn)->GetString().ToLower());
}

// FUNCTION: 0x009B49D0
void GASStringProto::StringToString(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    fn.Result->SetString(StringReceiver(fn)->GetString());
}

// FUNCTION: 0x009B4A30
void GASStringProto::StringToUpperCase(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    fn.Result->SetString(StringReceiver(fn)->GetString().ToUpper());
}

// FUNCTION: 0x009B4AB0
void GASStringCtorFunction::GlobalCtor(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_String &&
        !fn.ThisPtr->IsBuiltinPrototype())
    {
        // "new String(x)": the receiver keeps the value, which is also returned.
        GASStringObject *self = StringReceiver(fn);
        GASValue value(fn.NArgs > 0 ? fn.Arg(0) : GASValue(fn.Env->GetBuiltin(GASBuiltin_empty_)));
        self->SetValue(fn.Env, value);
        *fn.Result = value;
    }
    else if (fn.NArgs == 0)
        fn.Result->SetString(fn.Env->GetBuiltin(GASBuiltin_empty_));
    else
        fn.Result->SetString(fn.Arg(0).ToString(fn.Env));
}

// FUNCTION: 0x009B4C10
void GASStringObject::commonInit(GASEnvironment *penv)
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_String));
}

// FUNCTION: 0x009B4C60
void GASStringProto::StringCharAt(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    const GASString &text = StringReceiver(fn)->GetString();
    GASString ch = fn.Env->GetBuiltin(GASBuiltin_empty_);
    const int index = StringIndexArgument(fn, 0);
    if (index >= 0 && index < SignedLength(text))
        ch = ch.AppendChar(text.GetCharAt(index));
    fn.Result->SetString(ch);
}

// FUNCTION: 0x009B4D70
void GASStringProto::StringConcat(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    const GASString &text = StringReceiver(fn)->GetString();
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
    const GASStringObject *object = StringReceiver(fn);
    int start = 0;
    int length = -1;
    if (fn.NArgs >= 1)
        ReadRelativeIndex(fn, 0, object, start);
    if (fn.NArgs >= 2)
    {
        int end;
        ReadRelativeIndex(fn, 1, object, end);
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
    GPtr<GASArrayObject> retVal(
        static_cast<GASArrayObject *>(penv->OperatorNew(penv->GetGC()->pGlobal, penv->GetBuiltin(GASBuiltin_Array))),
        GPtr<GASArrayObject>::Adopt);

    const char *search = str.ToCStr();

    ClampStringCount(limit);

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
    const GASStringObject *object = StringReceiver(fn);
    int start = 0;
    int end = -1;
    if (fn.NArgs >= 1)
        start = StringIndexArgument(fn, 0);
    if (fn.NArgs >= 2)
    {
        end = StringIndexArgument(fn, 1);
        if (end < start)
        {
            if (start >= SignedLength(object->GetString()))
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

// FUNCTION: 0x009B53A0
GASStringCtorFunction::GASStringCtorFunction(GASStringContext *context) : GASCFunctionObject(GlobalCtor)
{
    for (int i = 0; StaticFunctionTable[i].Name; ++i)
    {
        const GASPropFlags flags(GASPropFlags::PropFlag_ReadOnly | GASPropFlags::PropFlag_DontDelete |
                                 GASPropFlags::PropFlag_DontEnum);
        SetConstMemberRaw(context, StaticFunctionTable[i].Name, GASValue(StaticFunctionTable[i].Function), flags);
    }
}

// String.fromCharCode
// FUNCTION: 0x009B5450
void GAS_StringFromCharCode(const GASFnCall &fn)
{
    GFxString result;
    for (int i = 0; i < fn.NArgs; ++i)
    {
        UInt32 ch = (UInt32)fn.Arg(i).ToNumber(fn.Env);
        result.AppendChar(ch);
    }
    fn.Result->SetString(fn.Env->CreateString(result));
}

// FUNCTION: 0x009B5530
void GASStringProto::StringSplit(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, String, "String");
    const GASStringObject *object = StringReceiver(fn);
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
        limit = StringIndexArgument(fn, 1);
        ClampStringCount(limit);
    }
    GPtr<GASArrayObject> result = StringSplit(fn.Env, object->GetString(), delimiters, limit);
    fn.Result->SetAsObject(result);
}

// FUNCTION: 0x009B5660 GASStringObject::~GASStringObject

// FUNCTION: 0x009B56C0
GASStringObject::GASStringObject(GASEnvironment *env) : GASObject(), Value(env->GetBuiltin(GASBuiltin_empty_))
{
    commonInit(env);
}

// FUNCTION: 0x009B5700
GASObject *GASStringCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    GASStringObject *pobj = new GASStringObject(penv);
    pobj->SetMemberRaw(penv->GetSC(), penv->GetBuiltin(GASBuiltin_length), GASValue(GASValue::UNSET));
    return pobj;
}

// FUNCTION: 0x009B5780 GASPrototype<GASStringObject,GASEnvironment>::GASPrototype

const GASNameFunction g_gasStringFunctionTable[] = {{"charAt", &GASStringProto::StringCharAt},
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

// FUNCTION: 0x009B5880 GASPrototype<GASStringObject,GASEnvironment>::GetMemberRaw

const GASNameFunction GASStringCtorFunction::StaticFunctionTable[] = {{"fromCharCode", &GAS_StringFromCharCode},
                                                                      {0, 0}};

// FUNCTION: 0x009B5A60
GASStringProto::GASStringProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASStringObject>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, g_gasStringFunctionTable, prototype);
}

// FUNCTION: 0x009B5AB0
GASFunctionRef GASStringCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASStringCtorFunction(&sc));
    GPtr<GASObject> proto(new GASStringProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor), GPtr<GASObject>::Adopt);
    gc->SetPrototype(GASBuiltin_String, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_String), GASValue(ctor));
    return ctor;
}
