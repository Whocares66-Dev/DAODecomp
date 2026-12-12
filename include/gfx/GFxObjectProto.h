#ifndef INC_GFXOBJECTPROTO_H
#define INC_GFXOBJECTPROTO_H

#include "GFxObject.h"
#include "GFxAction.h"

template <typename BaseClass, typename GASEnvironment> class GASPrototype : public BaseClass
{
  protected:
    GASFunctionWeakRef Constructor;

    GASFunctionWeakRef __Constructor__;

    GTL::garray<GWeakPtr<GASObject> > *pInterfaces;

    void InitFunctionMembers(GASStringContext *psc, const GASNameFunction *funcTable)
    {
        int i = 0;
        if (funcTable[i].Name)
        {
            GASPropFlags flags(GASPropFlags::PropFlag_DontEnum);
            do
            {
                BaseClass::SetMemberRaw(psc, psc->CreateConstString(funcTable[i].Name), funcTable[i].Function, flags);
                i++;
            } while (funcTable[i].Name);
        }
    }

    void InitFunctionMembers(GASStringContext *psc, const GASNameFunction *funcTable, GASObject *pprototype)
    {
        for (int i = 0; funcTable[i].Name; i++)
        {
            BaseClass::SetMemberRaw(psc, psc->CreateConstString(funcTable[i].Name),
                                    GASFunctionRef(*new GASCFunctionObject(psc, pprototype, funcTable[i].Function)),
                                    GASPropFlags::PropFlag_DontEnum);
        }
    }

  public:
    GASPrototype(GASStringContext *psc, const GASFunctionRef &constructor) : BaseClass(psc), pInterfaces(0)
    {
        SetConstructor(psc, constructor);
        Constructor->SetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_prototype), GASValue(this),
                                  GASPropFlags::PropFlag_DontEnum | GASPropFlags::PropFlag_DontDelete);
    }

    // The base class constructor takes the prototype (exe: 0x009A39E0 calls GASTextFormatObject(psc, pprototype)
    // 0x009A2B70, then no Set__proto__).
    GASPrototype(GASStringContext *psc, GASObject *pprototype, const GASFunctionRef &constructor)
        : BaseClass(psc, pprototype), pInterfaces(0)
    {
        SetConstructor(psc, constructor);
        Constructor->SetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_prototype), GASValue(this),
                                  GASPropFlags::PropFlag_DontEnum | GASPropFlags::PropFlag_DontDelete);
    }

    GASPrototype(GASStringContext *psc, GASObject *pprototype) : BaseClass(psc, pprototype), pInterfaces(0)
    {
    }

    ~GASPrototype()
    {
        if (pInterfaces)
            delete pInterfaces;
    }

    GASFunctionRef GetConstructor()
    {
        return Constructor;
    }
    bool SetConstructor(GASStringContext *psc, const GASValue &ctor)
    {
        Constructor = ctor.ToFunction(NULL);
        BaseClass::SetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_constructor), GASValue(GASValue::UNSET),
                                GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_DontEnum);
        return true;
    }

    inline bool GetMember(GASEnvironment *penv, const GASString &name, GASValue *val)
    {
        GUNUSED(penv);
        return GetMemberRaw(penv->GetSC(), name, val);
    }

    bool GetMemberRaw(GASStringContext *psc, const GASString &name, GASValue *val)
    {
        bool isConstructor2 =
            psc->GetBuiltin(GASBuiltin___constructor__).CompareBuiltIn_CaseCheck(name, psc->IsCaseSensitive());

        if (isConstructor2 ||
            psc->GetBuiltin(GASBuiltin_constructor).CompareBuiltIn_CaseCheck(name, psc->IsCaseSensitive()))
        {
            GASMember m;
            GASValue lval(GASValue::UNSET);

            if (GASObject::FindMember(psc, name, &m))
            {
                lval = m.GetMemberValue();
            }
            if (lval.IsSet())
                *val = lval;
            else
            {
                GASFunctionRef ctor = GetConstructor();
                if (isConstructor2)
                    ctor = __Constructor__;
                else
                    ctor = GetConstructor();
                if (ctor.IsNull())
                {
                    if (BaseClass::pProto)
                        return BaseClass::pProto->GetMemberRaw(psc, name, val);
                }
                val->SetAsFunction(ctor);
            }
            return true;
        }
        return BaseClass::GetMemberRaw(psc, name, val);
    }

    virtual bool IsBuiltinPrototype() const
    {
        return true;
    }

    void AddInterface(GASStringContext *psc, int index, GASFunctionObject *pinterface)
    {
        if (pInterfaces == 0 && pinterface == 0)
        {
            pInterfaces = new GTL::garray<GWeakPtr<GASObject> >(index);
            return;
        }
        GASSERT(pinterface);
        GASValue prototypeVal;
        if (pinterface->GetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_prototype), &prototypeVal))
        {
            (*pInterfaces)[index] = GPtr<GASObject>(prototypeVal.ToObject());
        }
    }

    bool DoesImplement(GASEnvironment *penv, const GASObject *prototype) const
    {
        if (BaseClass::DoesImplement(penv, prototype))
            return true;
        if (pInterfaces)
        {
            for (UInt i = 0, n = UInt(pInterfaces->size()); i < n; ++i)
            {
                GPtr<GASObject> intf = (*pInterfaces)[i];
                if (intf && intf->InstanceOf(penv, prototype))
                    return true;
            }
        }
        return false;
    }
};

class GASObjectProto : public GASPrototype<GASObject>
{
  public:
    GASObjectProto(GASStringContext *psc, GASObject *pprototype, const GASFunctionRef &constructor); // 0x0099DD30
    GASObjectProto(GASStringContext *psc, GASObject *pprototype);                                    // 0x0099DD80
    GASObjectProto(GASStringContext *psc, const GASFunctionRef &constructor);                        // 0x0099DDC0

    static void GlobalCtor(const GASFnCall &fn);           // 0x0099CDA0
    static void AddProperty(const GASFnCall &fn);          // 0x0099AEB0
    static void HasOwnProperty(const GASFnCall &fn);       // 0x0099B010
    static void IsPropertyEnumerable(const GASFnCall &fn); // 0x0099B210
    static void IsPrototypeOf(const GASFnCall &fn);        // 0x0099B2E0
    static void Watch(const GASFnCall &fn);                // 0x0099B080
    static void Unwatch(const GASFnCall &fn);              // 0x0099B190
    static void ToString(const GASFnCall &fn);
    static void ValueOf(const GASFnCall &fn);
};

class GASFunctionProto : public GASPrototype<GASObject>
{
  public:
    GASFunctionProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor,
                     bool initFuncs = true);

    static void GlobalCtor(const GASFnCall &fn);
    static void Apply(const GASFnCall &fn); // 0x00981530
    static void Call(const GASFnCall &fn);  // 0x00981220
    static void ToString(const GASFnCall &fn);
    static void ValueOf(const GASFnCall &fn);
};

class GASSuperObject : public GASObject
{
    GPtr<GASObject> SuperProto;
    GPtr<GASObject> SavedProto;
    GASObjectInterface *RealThis;
    GASFunctionRef Constructor;

  public:
    GASSuperObject(GASObject *superProtoArg, GASObjectInterface *_thisArg, const GASFunctionRef &ctorArg); // 0x00939C30

    virtual bool SetMember(GASEnvironment *envArg, const GASString &nameArg, const GASValue &valArg,
                           const GASPropFlags &flagsArg = GASPropFlags())
    {
        return SuperProto->SetMember(envArg, nameArg, valArg, flagsArg);
    }
    virtual bool SetMemberRaw(GASStringContext *scArg, const GASString &nameArg, const GASValue &valArg,
                              const GASPropFlags &flagsArg = GASPropFlags())
    {
        return SuperProto->SetMemberRaw(scArg, nameArg, valArg, flagsArg);
    }
    virtual bool GetMember(GASEnvironment *envArg, const GASString &nameArg, GASValue *valArg)
    {
        return SuperProto->GetMember(envArg, nameArg, valArg);
    }
    virtual bool GetMemberRaw(GASStringContext *scArg, const GASString &nameArg, GASValue *valArg)
    {
        return SuperProto->GetMemberRaw(scArg, nameArg, valArg);
    }
    virtual bool FindMember(GASStringContext *scArg, const GASString &nameArg, GASMember *memberArg)
    {
        return SuperProto->FindMember(scArg, nameArg, memberArg);
    }
    virtual bool DeleteMember(GASStringContext *scArg, const GASString &nameArg)
    {
        return SuperProto->DeleteMember(scArg, nameArg);
    }
    virtual bool SetMemberFlags(GASStringContext *scArg, const GASString &nameArg, const UByte flagsArg)
    {
        return SuperProto->SetMemberFlags(scArg, nameArg, flagsArg);
    }
    virtual void VisitMembers(GASStringContext *scArg, MemberVisitor *visitorArg, UInt visitFlagsArg) const
    {
        SuperProto->VisitMembers(scArg, visitorArg, visitFlagsArg);
    }
    virtual bool HasMember(GASStringContext *scArg, const GASString &nameArg, bool inclPrototypesArg)
    {
        return SuperProto->HasMember(scArg, nameArg, inclPrototypesArg);
    }

    GASObjectInterface *GetRealThis()
    {
        return RealThis;
    }

    virtual bool IsSuper() const
    {
        return true;
    }

    virtual GASFunctionRef Get__constructor__(GASStringContext *scArg)
    {
        GUNUSED(scArg);
        return Constructor;
    }

    void SetAltProto(GASObject *altProtoArg)
    {
        if (altProtoArg == SuperProto)
            return;
        GASSERT(!SavedProto);
        SavedProto = SuperProto;
        SuperProto = altProtoArg;
        pProto = SuperProto;
    }
    void ResetAltProto()
    {
        if (SavedProto)
        {
            SuperProto = SavedProto;
            SavedProto = NULL;
            pProto = SuperProto;
        }
    }
    GASObject *GetSuperProto()
    {
        return SuperProto;
    }
};

#endif
