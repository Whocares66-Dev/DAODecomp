#ifndef INC_GFXARRAY_H
#define INC_GFXARRAY_H

#include "GContainers.h"
#include "GFxAction.h"
#include "GFxObjectProto.h"

class GASRecursionGuard;
class GASArraySortFunctor;
class GASArraySortOnFunctor;
class GASArrayObject;
class GASArrayProto;
class GASArrayCtorFunction;

class GASRecursionGuard
{
  public:
    GASRecursionGuard(const GASArrayObject *pThis);
    ~GASRecursionGuard();
    int Count() const;

  private:
    const GASArrayObject *ThisPtr;
};

class GASArraySortFunctor
{
  public:
    GASArraySortFunctor()
    {
    }
    GASArraySortFunctor(GASObjectInterface *pThisArg, int flagsArg, const GASFunctionRef &funcArg,
                        GASEnvironment *envArg, const GFxLog *logArg = 0)
        : This(pThisArg), Flags(flagsArg), Func(funcArg), Env(envArg), LogPtr(logArg)
    {
    }

    int Compare(const GASValue *a, const GASValue *b) const;
    bool operator()(const GASValue *aArg, const GASValue *bArg) const
    {
        return Compare(aArg, bArg) < 0;
    }

  private:
    GASObjectInterface *This;
    int Flags;
    GASFunctionRef Func;
    GASEnvironment *Env;
    const GFxLog *LogPtr;
};

class GASArraySortOnFunctor
{
  public:
    GASArraySortOnFunctor(GASObjectInterface *pThis, const GTL::garray_cc<GASString> &fieldArray,
                          const GTL::garray<int> &flagsArray, GASEnvironment *env, const GFxLog *log = 0);

    int Compare(const GASValue *a, const GASValue *b) const;
    bool operator()(const GASValue *aArg, const GASValue *bArg) const
    {
        return Compare(aArg, bArg) < 0;
    }

  private:
    GASObjectInterface *This;
    const GTL::garray_cc<GASString> *FieldArray;
    GASEnvironment *Env;
    const GFxLog *LogPtr;
    GTL::garray<GASArraySortFunctor> FunctorArray;
};

class GASArrayObject : public GASObject
{
    friend class GASArrayProto;
    friend class GASArrayCtorFunction;

  protected:
    void InitArray(const GASFnCall &fn);

  public:
    enum SortFlags
    {
        SortFlags_CaseInsensitive = 1,
        SortFlags_Descending = 2,
        SortFlags_UniqueSort = 4,
        SortFlags_ReturnIndexedArray = 8,
        SortFlags_Numeric = 16
    };

    friend class GASRecursionGuard;

    GASArrayObject(GASEnvironment *penv);                         // 0x009B8570
    GASArrayObject(GASStringContext *psc);                        // 0x009B8600
    GASArrayObject(GASStringContext *psc, GASObject *pprototype); // 0x009B8670
    ~GASArrayObject();                                            // 0x009B86C0
    virtual bool SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                           const GASPropFlags &flags = GASPropFlags());
    virtual bool SetMember(GASEnvironment *penv, const GASValue &name, const GASValue &val,
                           const GASPropFlags &flags = GASPropFlags());                // 0x009B6D50
    virtual bool GetMember(GASEnvironment *penv, const GASValue &name, GASValue *val); // 0x009B61B0
    using GASObject::GetMember;
    virtual bool GetMemberRaw(GASStringContext *psc, const GASString &name, GASValue *val);
    virtual bool DeleteMember(GASStringContext *psc, const GASString &name);
    virtual void VisitMembers(GASStringContext *psc, MemberVisitor *pvisitor, UInt visitFlags) const;
    virtual bool HasMember(GASStringContext *psc, const GASString &name, bool inclPrototypes);

    virtual const char *GetTextValue(GASEnvironment *penv) const;
    virtual ObjectType GetObjectType() const;

    int GetSize() const
    {
        return (UInt)Elements.size();
    }
    void Resize(int newSize);
    GASValue *GetElementPtr(int iArg)
    {
        return Elements[iArg];
    }
    const GASValue *GetElementPtr(int iArg) const
    {
        return Elements[iArg];
    }
    void SetElement(int i, const GASValue &val);
    void PushBack(const GASValue &val);
    void PushBack();
    void PopBack();
    void PopFront();
    void RemoveElements(int start, int count);
    void InsertEmpty(int start, int count);
    const char *JoinToString(GASEnvironment *pEnv, const char *pDelimiter) const;
    void Concat(const GASValue &val);
    void Concat(GASEnvironment *penv, const GASValue &val); // 0x009B6E70
    void ShallowCopyFrom(const GASArrayObject &ao);
    void MakeDeepCopy();
    void DetachAll();
    void Reverse();

    template <class SortFunctor> void Sort(SortFunctor &sf)
    {
        if (Elements.size() > 0)
        {
            GArrayAdaptor<GASValue *> a(&Elements[0], (UInt)Elements.size());
            GAlg::QuickSort(a, sf);
        }
    }

    static int ParseIndex(const GASString &name);

    bool RecursionLimitReached() const;
    const GFxLog *GetLogPtr() const
    {
        return LogPtr;
    }

  private:
    void CallProlog() const
    {
        RecursionCount++;
    }
    void CallEpilog() const
    {
        RecursionCount--;
    }

    const GFxLog *LogPtr;
    GTL::garray<GASValue *> Elements;
    mutable GFxString StringValue;
    mutable int RecursionCount;
};

class GASArrayProto : public GASPrototype<GASArrayObject>
{
  public:
    GASArrayProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor);

    static void GlobalCtor(const GASFnCall &fn); // 0x009B8860
    static void DeclareArray(const GASFnCall &fn);
    static void concat(const GASFnCall &fn);   // 0x009B6FD0
    static void join(const GASFnCall &fn);     // 0x009B6080
    static void pop(const GASFnCall &fn);      // 0x009B6AC0
    static void reverse(const GASFnCall &fn);  // 0x009B6160
    static void shift(const GASFnCall &fn);    // 0x009B6B40
    static void unshift(const GASFnCall &fn);  // 0x009B6BC0
    static void push(const GASFnCall &fn);     // 0x009B70B0
    static void slice(const GASFnCall &fn);    // 0x009B7130
    static void splice(const GASFnCall &fn);   // 0x009B7250
    static void sort(const GASFnCall &fn);     // 0x009B7F60
    static void sortOn(const GASFnCall &fn);   // 0x009B8160
    static void toString(const GASFnCall &fn); // 0x009B6550
    static void valueOf(const GASFnCall &fn);  // 0x009B6630
};

class GASArrayCtorFunction : public GASCFunctionObject
{
  public:
    GASArrayCtorFunction(GASStringContext *psc);                    // 0x009B8E70
    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x009B8F80

    static void GlobalCtor(const GASFnCall &fn); // 0x009B8740

    static GASFunctionRef Register(GASGlobalContext *pgc); // 0x009B8FB0
};

#endif
