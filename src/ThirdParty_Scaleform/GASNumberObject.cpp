// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxNumber.h"
#include <float.h>

unsigned int __cdecl gfc_sprintf(char *, unsigned int, const char *, ...);

extern const GASNameFunction g_gasNumberFunctionTable[];

struct NumberConstant
{
    const char *Name;
    GASNumber (*GetValue)();
};

extern const NumberConstant g_gasNumberConstants[];

static const UByte s_gasNumberNaN[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xFF};
static const UByte s_gasNumberPosInf[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x7F};
static const UByte s_gasNumberNegInf[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xFF};
static const UByte s_gasNumberMinValue[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00};
static const UByte s_gasNumberMaxValue[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xEF, 0x7F};
static const UByte s_gasNumberNegZero[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80};
static const UByte s_gasNumberPosZero[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

// FUNCTION: 0x009B29C0
GASNumber GASNumberUtil::NaN()
{
    return *static_cast<const Double *>(static_cast<const void *>(s_gasNumberNaN));
}

// FUNCTION: 0x009B29D0
GASNumber GASNumberUtil::POSITIVE_INFINITY()
{
    return *static_cast<const Double *>(static_cast<const void *>(s_gasNumberPosInf));
}

// FUNCTION: 0x009B29E0
GASNumber GASNumberUtil::NEGATIVE_INFINITY()
{
    return *static_cast<const Double *>(static_cast<const void *>(s_gasNumberNegInf));
}

// FUNCTION: 0x009B29F0
GASNumber GASNumberUtil::MIN_VALUE()
{
    return *static_cast<const Double *>(static_cast<const void *>(s_gasNumberMinValue));
}

// FUNCTION: 0x009B2A00
GASNumber GASNumberUtil::MAX_VALUE()
{
    return *static_cast<const Double *>(static_cast<const void *>(s_gasNumberMaxValue));
}

// FUNCTION: 0x009B2A10
bool GASNumberUtil::IsPOSITIVE_ZERO(GASNumber value)
{
    return memcmp(&value, s_gasNumberPosZero, sizeof(value)) == 0;
}

// FUNCTION: 0x009B2AB0
bool GASNumberUtil::IsNEGATIVE_ZERO(GASNumber value)
{
    return memcmp(&value, s_gasNumberNegZero, sizeof(value)) == 0;
}

// FUNCTION: 0x009B2B50
const char *GASNumberUtil::IntToString(SInt32 value, GFxString &destStr, int radix)
{
    char buffer[129];
    char *text = buffer;
    switch (radix)
    {
    case 2: {
        unsigned mask = 1;
        char *p = buffer + 128;
        *p = 0;
        text = 0;
        for (int i = 32; i; --i)
        {
            --p;
            if (value & mask)
            {
                *p = '1';
                text = p;
            }
            else
                *p = '0';
            if (!(mask <<= 1))
                mask = 1;
        }
        if (!text)
            text = buffer + 127;
        break;
    }
    case 8:
        gfc_sprintf(buffer, 129, "%o", value);
        break;
    case 16:
        gfc_sprintf(buffer, 129, "%x", value);
        break;
    default:
        gfc_sprintf(text, 129, "%d", value);
        break;
    }
    destStr = text;
    return destStr.ToCStr();
}

// FUNCTION: 0x009B2C60
void GASNumberObject::SetValue(GASEnvironment *env, const GASValue &value)
{
    Value = value.ToNumber(env);
}

// FUNCTION: 0x009B2C80
GASValue GASNumberObject::GetValue() const
{
    return GASValue(Value);
}

// Number.prototype.valueOf
// FUNCTION: 0x009B2C90
void GAS_NumberValueOf(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Number, "Number");
    GASNumberObject *pthis = (GASNumberObject *)fn.ThisPtr;
    fn.Result->SetNumber(pthis->GetValue().ToNumber(fn.Env));
}

// FUNCTION: 0x009B2D20
void GASNumberCtorFunction::GlobalCtor(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObject::Object_Number && !fn.ThisPtr->IsBuiltinPrototype())
    {
        GASNumberObject *nobj = static_cast<GASNumberObject *>(fn.ThisPtr);
        GASValue retVal = (fn.NArgs > 0) ? fn.Arg(0) : GASValue();
        nobj->SetValue(fn.Env, retVal);
        *fn.Result = retVal;
    }
    else
        fn.Result->SetNumber((fn.NArgs == 0) ? 0 : fn.Arg(0).ToNumber(fn.Env));
}

// FUNCTION: 0x009B2E20
const char *GASNumberUtil::ToString(GASNumber value, GFxString &destStr, int radix)
{
    char fmt[20];
    char buf[129];
    const char *format;
    if (radix > 0)
        format = "%.14g";
    else
    {
        gfc_sprintf(fmt, 20, "%%.%dg", radix >= -14 ? -radix : 14);
        format = fmt;
        radix = 10;
    }
    if (IsNaN(value))
        destStr = "NaN";
    else if (IsPOSITIVE_INFINITY(value))
        destStr = "Infinity";
    else if (IsNEGATIVE_INFINITY(value))
        destStr = "-Infinity";
    else
    {
        switch (radix)
        {
        case 10:
            gfc_sprintf(buf, 129, format, value);
            break;
        case 2:
        case 8:
        case 16:
            return IntToString((SInt32)value, destStr, radix);
        }
        destStr = buf;
    }
    return destStr.ToCStr();
}

// FUNCTION: 0x009B2FA0
void GASNumberObject::CommonInit(GASEnvironment *penv)
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Number));
}

// FUNCTION: 0x009B2FF0
const char *GASNumberObject::ToString(GFxString &destStr, int radix) const
{
    return GASNumberUtil::ToString(Value, destStr, radix);
}

// FUNCTION: 0x009B3010
void GASNumberProto::NumberToString(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Number, "Number");
    GASNumberObject *pthis = (GASNumberObject *)fn.ThisPtr;
    int radix = 10;
    GFxString str;

    if (fn.NArgs > 0)
        radix = (int)fn.Arg(0).ToNumber(fn.Env);

    fn.Result->SetString(fn.Env->CreateString(pthis->ToString(str, radix)));
}

// FUNCTION: 0x009B30F0
GASNumberCtorFunction::GASNumberCtorFunction(GASStringContext *context) : GASCFunctionObject(GlobalCtor)
{
    GASObjectInterface *object = this;
    for (int i = 0; g_gasNumberConstants[i].Name; ++i)
    {
        const GASPropFlags flags(GASPropFlags::PropFlag_DontEnum | GASPropFlags::PropFlag_DontDelete |
                                 GASPropFlags::PropFlag_ReadOnly);
        GASValue value(g_gasNumberConstants[i].GetValue());
        object->SetMemberRaw(context, context->CreateConstString(g_gasNumberConstants[i].Name), value, flags);
    }
}

// FUNCTION: 0x009B3200
const char *GASNumberObject::GetTextValue(GASEnvironment *) const
{
    return ToString(StringValue, 10);
}

// FUNCTION: 0x009B3230 GASNumberObject::~GASNumberObject

// FUNCTION: 0x009B3810
GASObject *GASNumberCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASNumberObject(penv);
}

// FUNCTION: 0x009B32A0
GASNumberObject::GASNumberObject(GASEnvironment *env) : GASObject(), Value(0)
{
    CommonInit(env);
}

// FUNCTION: 0x009B32E0 GASPrototype<GASNumberObject,GASEnvironment>::GASPrototype

// FUNCTION: 0x009B33F0 GASPrototype<GASNumberObject,GASEnvironment>::GetMemberRaw

// FUNCTION: 0x009B35B0 GASPrototype<GASNumberObject,GASEnvironment>::DoesImplement

const GASNameFunction g_gasNumberFunctionTable[] = {
    {"toString", &GASNumberProto::NumberToString}, {"valueOf", &GAS_NumberValueOf}, {0, 0}};

// FUNCTION: 0x009B3680 GASPrototype<GASNumberObject,GASEnvironment>::AddInterface

const NumberConstant g_gasNumberConstants[] = {{"MAX_VALUE", &GASNumberUtil::MAX_VALUE},
                                               {"MIN_VALUE", &GASNumberUtil::MIN_VALUE},
                                               {"NaN", &GASNumberUtil::NaN},
                                               {"NEGATIVE_INFINITY", &GASNumberUtil::NEGATIVE_INFINITY},
                                               {"POSITIVE_INFINITY", &GASNumberUtil::POSITIVE_INFINITY},
                                               {0, 0}};

// FUNCTION: 0x009B3840
GASNumberProto::GASNumberProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASNumberObject>(psc, prototype, constructor)
{
    InitFunctionMembers(psc, g_gasNumberFunctionTable, prototype);
}

// FUNCTION: 0x009B3880
GASFunctionRef GASNumberCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASNumberCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASNumberProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_Number, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Number), GASValue(ctor));
    return ctor;
}
