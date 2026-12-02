#ifndef INC_GFXSTRINGOBJECT_H
#define INC_GFXSTRINGOBJECT_H

#include "GFxAction.h"
#include "GFxObjectProto.h"

class GASStringObject;
class GASStringProto;
class GASStringCtorFunction;

class GASArrayObject;
class GASEnvironment;

class GASStringObject : public GASObject
{
  protected:
    GASString Value;

    void commonInit(GASEnvironment *penv);

  public:
    GASStringObject(GASStringContext *scArg) : GASObject(), Value(scArg->GetBuiltin(GASBuiltin_empty_))
    {
    }
    GASStringObject(GASStringContext *psc, GASObject *pprototype)
        : GASObject(), Value(psc->GetBuiltin(GASBuiltin_empty_))
    {
        Set__proto__(psc, pprototype);
    }
    GASStringObject(GASEnvironment *penv);
    GASStringObject(GASEnvironment *penv, const GASString &val);

    bool GetMemberRaw(GASStringContext *psc, const GASString &name, GASValue *val);
    const char *GetTextValue(GASEnvironment * = 0) const;
    ObjectType GetObjectType() const
    {
        return Object_String;
    }

    const GASString &GetString() const
    {
        return Value;
    }
    void SetString(const GASString &valArg)
    {
        Value = valArg;
    }

    virtual void SetValue(GASEnvironment *penv, const GASValue &);
    virtual GASValue GetValue() const;
};

class GASStringProto : public GASPrototype<GASStringObject>
{
  public:
    GASStringProto(GASStringContext *psc, GASObject *pprototype, const GASFunctionRef &constructor);

    static void GlobalCtor(const GASFnCall &fn);

    static void StringCharAt(const GASFnCall &fn);
    static void StringCharCodeAt(const GASFnCall &fn);
    static void StringConcat(const GASFnCall &fn);
    static void StringIndexOf(const GASFnCall &fn);
    static void StringLastIndexOf(const GASFnCall &fn);
    static void StringSlice(const GASFnCall &fn);
    static void StringSplit(const GASFnCall &fn);
    static void StringSubstr(const GASFnCall &fn);
    static void StringSubstring(const GASFnCall &fn);
    static void StringToLowerCase(const GASFnCall &fn);
    static void StringToString(const GASFnCall &fn);
    static void StringToUpperCase(const GASFnCall &fn);
    static void StringValueOf(const GASFnCall &fn);

    static GASString StringSubstring(const GASString &str, int start, int length);
    static GPtr<GASArrayObject> StringSplit(GASEnvironment *penv, const GASString &str, const char *delimiters,
                                            int limit = 0x3FFFFFFF);

    static GASString CreateStringFromCStr(GASStringContext *psc, const char *start, const char *end = 0);
};

class GASStringCtorFunction : public GASCFunctionObject
{
    static const GASNameFunction StaticFunctionTable[];

    static void StringFromCharCode(const GASFnCall &fn);

  public:
    static GASFunctionRef Register(GASGlobalContext *gc); // 0x009B5AB0
    GASStringCtorFunction(GASStringContext *psc);

    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x009B5700

    static void GlobalCtor(const GASFnCall &fn);
};

#endif
