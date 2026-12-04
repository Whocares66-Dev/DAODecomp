#ifndef INC_GFXVALUE_H
#define INC_GFXVALUE_H

#include "GRefCount.h"
#include "GTLTypes.h"
#include "GFxActionTypes.h"
#include "GFxFunction.h"

class GASValue;
class GASFnCall;

class GFxCharacterHandle;
class GASEnvironment;

struct GASValueProperty : public GRefCountBase<GASValueProperty>
{
    GASFunctionRef GetterMethod;
    GASFunctionRef SetterMethod;

    GASValueProperty(const GASFunctionRef &getterMethod, const GASFunctionRef &setterMethod); // 0x00982E60
};

#if defined(GFC_CC_MSVC) && defined(GFC_CPU_X86)

#pragma pack(push, 4)
#endif

class GASValue
{
  public:
#if defined(GFC_BUILD_DEFINE_NEW) && defined(GFC_DEFINE_NEW)
#undef new
#endif
    GFC_MEMORY_REDEFINE_NEW(GASValue)
#if defined(GFC_BUILD_DEFINE_NEW) && defined(GFC_DEFINE_NEW)
#define new GFC_DEFINE_NEW
#endif

    enum type
    {
        UNDEFINED,
        NULLTYPE,
        BOOLEAN,
        NUMBER,

        INTEGER,

        STRING,
        OBJECT,
        CHARACTER,
        FUNCTION,
        PROPERTY,

        UNSET,
        FUNCTION_11,
        RESOLVEHANDLER
    };

    struct TypeDesc
    {
        UByte Type;

        UByte PropFlags;
    };

    struct ValueType : public TypeDesc
    {
        union {
            GASStringNode *pStringNode;
            GASObject *pObjectValue;
            GFxCharacterHandle *pCharHandle;
            GASValueProperty *pProperty;
            GASFunctionRefBase FunctionValue;
            bool BooleanValue;
        };
    };

    struct NumericType : public TypeDesc
    {
#if defined(GFC_CC_MSVC) && defined(GFC_CPU_X86)

#endif
        union {
            SInt32 Int32Value;
            UInt32 UInt32Value;
            GASNumberValue NumberValue;
        };
    };

    union {
        TypeDesc T;
        ValueType V;
        NumericType NV;
    };

    GASValue()
    {
        T.Type = UNDEFINED;
    }
    GASValue(type typeValArg)
    {
        T.Type = (UByte)typeValArg;
    }
    GASValue(const GASString &strArg)
    {
        T.Type = STRING;
        V.pStringNode = strArg.GetNode();
        V.pStringNode->AddRef();
    }
    // A value of the given type holding a string (0x00928B10 stores a lazily
    // registered class name as type FUNCTION_11).
    GASValue(const GASString &strArg, type typeArg)
    {
        T.Type = (UByte)typeArg;
        V.pStringNode = strArg.GetNode();
        V.pStringNode->AddRef();
    }
    GASValue(bool valArg)
    {
        T.Type = BOOLEAN;
        V.BooleanValue = valArg;
    }
    GASValue(int valArg)
    {
        T.Type = INTEGER;
        NV.Int32Value = SInt32(valArg);
    }
    GASValue(long valArg)
    {
        T.Type = INTEGER;
        NV.Int32Value = SInt32(valArg);
    }

    GASValue(GASNumber valArg)
    {
        T.Type = NUMBER;
        NV.NumberValue = valArg;
    }
#ifndef GFC_NO_DOUBLE
    GASValue(Float valArg)
    {
        T.Type = NUMBER;
        NV.NumberValue = double(valArg);
    }
#endif

    GASValue(GASObject *obj);             // 0x00982B90
    GASValue(GFxASCharacter *pcharacter); // 0x00982C00
    GASValue(GASCFunctionPtr func);
    GASValue(const GASFunctionRef &func); // 0x00982C80
    GASValue(const GASFunctionRef &getter, const GASFunctionRef &setter);

    GASValue(const GASValue &v); // 0x00982A50

    ~GASValue()
    {
        if (T.Type >= STRING)
            DropRefs();
    }

    void DropRefs(); // 0x00983360

    void operator=(const GASValue &v); // 0x00983480

    type GetType() const
    {
        return (type)T.Type;
    }
    bool TypesMatch(const GASValue &valArg) const
    {
        if (GetType() != valArg.GetType())
        {

            return ((GetType() == NUMBER || GetType() == INTEGER) &&
                    (valArg.GetType() == NUMBER || valArg.GetType() == INTEGER));
        }
        return true;
    }

    UByte GetPropFlags() const
    {
        return T.PropFlags;
    }
    void SetPropFlags(UByte fArg)
    {
        T.PropFlags = fArg;
    }

    bool IsObject() const
    {
        return T.Type == OBJECT;
    }
    bool IsFunction() const
    {
        return T.Type == FUNCTION || T.Type == FUNCTION_11;
    }
    bool IsUndefined() const
    {
        return T.Type == UNDEFINED;
    }
    bool IsCharacter() const
    {
        return T.Type == CHARACTER;
    }
    bool IsString() const
    {
        return T.Type == STRING;
    }
    bool IsNumber() const
    {
        return T.Type == NUMBER || T.Type == INTEGER;
    }
    bool IsFloatingNumber() const
    {
        return T.Type == NUMBER;
    }
    bool IsIntegerNumber() const
    {
        return T.Type == INTEGER;
    }
    bool IsBoolean() const
    {
        return T.Type == BOOLEAN;
    }
    bool IsNull() const
    {
        return T.Type == NULLTYPE;
    }
    bool IsSet() const
    {
        return T.Type != UNSET;
    }
    bool IsProperty() const
    {
        return T.Type == PROPERTY;
    }
    bool IsResolveHandler() const
    {
        return T.Type == RESOLVEHANDLER;
    }
    // A function's name (type 11), resolved through ResolveFunctionName (0x00982D40 tests the type).
    bool IsFunctionName() const
    {
        return T.Type == FUNCTION_11;
    }
    bool IsPrimitive() const
    {
        return IsString() || IsBoolean() || IsNull() || IsNumber();
    }

    GASString ToString(GASEnvironment *penv, int precision = -1) const; // 0x00983980
    GASString ToStringVersioned(GASEnvironment *penv, UInt version) const;

    GASString ToDebugString(GASEnvironment *penv) const;

    GASString ToStringImpl(GASEnvironment *penv, int precision, bool debug) const; // 0x009835B0

    GASNumber ToNumber(GASEnvironment *penv) const; // 0x00983A20
    SInt32 ToInt32(GASEnvironment *penv) const;     // 0x00983C00
    UInt32 ToUInt32(GASEnvironment *penv) const;    // 0x00983CF0

    bool ToBool(const GASEnvironment *penv) const;                           // 0x00982F20
    GASObject *ToObject(const GASEnvironment *penv = NULL) const;            // 0x00983120
    GFxASCharacter *ToASCharacter(const GASEnvironment *penv) const;         // 0x00982CA0
    GASObjectInterface *ToObjectInterface(const GASEnvironment *penv) const; // 0x00983240
    GASFunctionRef ToFunction() const;
    GASFunctionRef ToFunction(const GASEnvironment *penv) const; // 0x00983020
    GASFunctionRef ToResolveHandler() const;                     // 0x00982CD0
    // A FUNCTION_11 value holds a function's name: this looks the function up through penv's context.
    GASFunctionRef ResolveFunctionName(const GASEnvironment *penv) const; // 0x00982D40

    enum Hint
    {
        NoHint,
        HintToNumber,
        HintToString
    };
    GASValue ToPrimitive(GASEnvironment *penv, Hint hint = NoHint) const;

    void ConvertToNumber(GASEnvironment *penv); // 0x00983DF0
    void ConvertToString(GASEnvironment *penv);
    void ConvertToStringVersioned(GASEnvironment *penv, UInt version);

    void SetUndefined()
    {
        DropRefs();
        T.Type = UNDEFINED;
    }
    void SetNull()
    {
        DropRefs();
        T.Type = NULLTYPE;
    }
    void SetString(const GASString &strArg)
    {
        if (T.Type >= STRING)
            DropRefs();
        T.Type = STRING;
        V.pStringNode = strArg.GetNode();
        V.pStringNode->AddRef();
    }
    void SetNumber(GASNumber valArg)
    {
        if (T.Type >= STRING)
            DropRefs();
        T.Type = NUMBER;
        NV.NumberValue = valArg;
    }
    void SetBool(bool valArg)
    {
        DropRefs();
        T.Type = BOOLEAN;
        V.BooleanValue = valArg;
    }
    void SetInt(int valArg)
    {
        if (T.Type >= STRING)
            DropRefs();
        T.Type = INTEGER;
        NV.Int32Value = valArg;
    }
    void SetUInt(UInt valArg)
    {
        if (T.Type >= STRING)
            DropRefs();
        T.Type = INTEGER;
        NV.UInt32Value = valArg;
    }
    void SetAsObject(GASObject *pobj);                    // 0x00984200
    void SetAsCharacterHandle(GFxCharacterHandle *pchar); // 0x00983E70
    void SetAsCharacter(GFxASCharacter *pchar);           // 0x00983EA0
    void SetAsObjectInterface(GASObjectInterface *pobj);
    void SetAsFunction(const GASFunctionRefBase &func); // 0x00983ED0
    void SetAsResolveHandler(const GASFunctionRefBase &func);
    void SetUnset()
    {
        DropRefs();
        T.Type = UNSET;
    }

    bool IsEqual(GASEnvironment *penv, const GASValue &v) const;

    GASValue Compare(GASEnvironment *penv, const GASValue &v, int action) const;
    void Add(GASEnvironment *penv, const GASValue &v);
    void Sub(GASEnvironment *envArg, const GASValue &vArg)
    {
        SetNumber(ToNumber(envArg) - vArg.ToNumber(envArg));
    }
    void Mul(GASEnvironment *envArg, const GASValue &vArg)
    {
        SetNumber(ToNumber(envArg) * vArg.ToNumber(envArg));
    }
    void Div(GASEnvironment *envArg, const GASValue &vArg)
    {
        SetNumber(ToNumber(envArg) / vArg.ToNumber(envArg));
    }
    void And(GASEnvironment *envArg, const GASValue &vArg)
    {
        SetInt(ToInt32(envArg) & vArg.ToInt32(envArg));
    }
    void Or(GASEnvironment *envArg, const GASValue &vArg)
    {
        SetInt(ToInt32(envArg) | vArg.ToInt32(envArg));
    }
    void Xor(GASEnvironment *envArg, const GASValue &vArg)
    {
        SetInt(ToInt32(envArg) ^ vArg.ToInt32(envArg));
    }
    void Shl(GASEnvironment *envArg, const GASValue &vArg)
    {
        SetInt(ToInt32(envArg) << vArg.ToInt32(envArg));
    }
    void Asr(GASEnvironment *envArg, const GASValue &vArg)
    {
        SetInt(ToInt32(envArg) >> vArg.ToInt32(envArg));
    }
    void Lsr(GASEnvironment *envArg, const GASValue &vArg)
    {
        SetInt((ToUInt32(envArg) >> vArg.ToInt32(envArg)));
    }

    void StringConcat(GASEnvironment *penv, const GASString &str);

    bool GetPropertyValue(GASEnvironment *penv, GASObjectInterface *pthis, GASValue *value) const; // 0x00983070
    void SetPropertyValue(GASEnvironment *penv, GASObjectInterface *pthis, const GASValue &val);   // 0x00984C40

    const GASString &GetCharacterNamePath(GASEnvironment *penv) const; // 0x00982D00
};

#if defined(GFC_CC_MSVC) && defined(GFC_CPU_X86)
#pragma pack(pop)
#endif

class GASFnCall : public GFxLogBase<GASFnCall>
{
  public:
    GASValue *Result;
    GASObjectInterface *ThisPtr;
    GASFunctionRef ThisFunctionRef;
    GASEnvironment *Env;
    int NArgs;
    int FirstArgBottomIndex;

    GASFnCall(GASValue *resInArg, GASObjectInterface *thisInArg, GASEnvironment *envInArg, int nargsInArg,
              int firstInArg) // 0x00931680
        : Result(resInArg), ThisPtr(thisInArg), Env(envInArg), NArgs(nargsInArg), FirstArgBottomIndex(firstInArg)
    {
    }

    GASFnCall(GASValue *resInArg, const GASValue &thisInArg, GASEnvironment *envInArg, int nargsInArg,
              int firstInArg) // 0x009316C0
        : Result(resInArg), ThisPtr(thisInArg.ToObjectInterface(envInArg)), Env(envInArg), NArgs(nargsInArg),
          FirstArgBottomIndex(firstInArg)
    {
        GASSERT(!thisInArg.IsPrimitive());
        if (thisInArg.IsFunction())
            ThisFunctionRef = thisInArg.ToFunction(envInArg);
    }

    // Inline; its out-of-line copy (0x00931740) is called where a caller does not expand it.
    virtual ~GASFnCall()
    {
    }

    GASValue &Arg(int n) const; // 0x00983430

    GFxLog *GetLog() const;
    bool IsVerboseAction() const;
    virtual bool IsVerboseActionErrors() const; // 0x00982E10 (vftable 0x00B4A824 slot 1)

    bool CheckThisPtr(UInt type) const;                                             // 0x00982E20
    void ThisPtrError(const char *className, const char *psrcfile, int line) const; // 0x00982E40
    bool CheckThisPtr(UInt type, const char *className, const char *psrcfile, int line) const;
};

#ifdef GFC_BUILD_DEBUG
#define CHECK_THIS_PTR(fn, classname, classnamestr)                                                                    \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(fn).CheckThisPtr(GASObjectInterface::Object_##classname))                                                \
        {                                                                                                              \
            (fn).ThisPtrError(classnamestr, __FILE__, __LINE__);                                                       \
            return;                                                                                                    \
        }                                                                                                              \
    } while (0)
#else
#define CHECK_THIS_PTR(fn, classname, classnamestr)                                                                    \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(fn).CheckThisPtr(GASObjectInterface::Object_##classname))                                                \
        {                                                                                                              \
            (fn).ThisPtrError(classnamestr, NULL, 0);                                                                  \
            return;                                                                                                    \
        }                                                                                                              \
    } while (0)
#endif

#endif
