#ifndef INC_GFXOBJECT_H
#define INC_GFXOBJECT_H
#include "NoWinClassMacros.h"

#include "GRefCount.h"
#include "GTLTypes.h"
#include "GFxASString.h"
#include "GFxPlayer.h"
#include "GFxActionTypes.h"
#include "GFxStringBuiltins.h"
#include "GFxFunction.h"
#include "GFxValue.h"

class GASPropFlags;
class GASMember;
class GASObject;
class GASObjectInterface;
class GASObjectProto;
class GASObjectCtorFunction;
class GASFunctionObject;
class GASCFunctionObject;
class GASAsFunctionObject;
class GFxMovieRoot;
class GFxCharacterHandle;
class GASActionBuffer;
class GASFunctionProto;
class GASFunctionCtorFunction;
class GASCustomFunctionObject;
class GASSuperObject;

template <typename BaseClass, typename GASEnvironment = GASEnvironment> class GASPrototype;

class GASEnvironment;
class GFxSprite;

class GASPropFlags
{
  public:
    UByte Flags;

    enum PropFlagConstants
    {
        PropFlag_ReadOnly = 0x04,
        PropFlag_DontDelete = 0x02,
        PropFlag_DontEnum = 0x01,
        PropFlag_Mask = 0x07
    };

    GASPropFlags()
    {
        Flags = 0;
    }

    GASPropFlags(UByte flagsArg)
    {
        Flags = flagsArg;
    }

    GASPropFlags(bool readOnlyArg, bool dontDeleteArg, bool dontEnumArg)
    {
        Flags = (UByte)(((readOnlyArg) ? PropFlag_ReadOnly : 0) | ((dontDeleteArg) ? PropFlag_DontDelete : 0) |
                        ((dontEnumArg) ? PropFlag_DontEnum : 0));
    }

    bool GetReadOnly() const
    {
        return ((Flags & PropFlag_ReadOnly) ? true : false);
    }
    bool GetDontDelete() const
    {
        return ((Flags & PropFlag_DontDelete) ? true : false);
    }
    bool GetDontEnum() const
    {
        return ((Flags & PropFlag_DontEnum) ? true : false);
    }
    UByte GetFlags() const
    {
        return Flags;
    }

    UByte SetFlags(UByte setTrueArg, UByte setFalseArg)
    {
        Flags = Flags & (~setFalseArg);
        Flags |= setTrueArg;
        return GetFlags();
    }
    UByte SetFlags(UByte flagsArg)
    {
        Flags = flagsArg;
        return GetFlags();
    }
};

class GASMember
{
  public:
    GASValue Value;

    GASMember()
    {
        Value.SetPropFlags(0);
    }

    GASMember(const GASValue &valueArg, const GASPropFlags flagsArg = GASPropFlags()) : Value(valueArg)
    {
        Value.SetPropFlags(flagsArg.GetFlags());
    }

    GASMember(const GASMember &srcArg) : Value(srcArg.Value)
    {

        Value.SetPropFlags(srcArg.Value.GetPropFlags());
    }

    void operator=(const GASMember &srcArg)
    {

        Value = srcArg.Value;
        Value.SetPropFlags(srcArg.Value.GetPropFlags());
    }

    const GASValue &GetMemberValue() const
    {
        return Value;
    }
    GASPropFlags GetMemberFlags() const
    {
        return GASPropFlags(Value.GetPropFlags());
    }
    void SetMemberValue(const GASValue &valueArg)
    {
        Value = valueArg;
    }
    void SetMemberFlags(const GASPropFlags &flagsArg)
    {
        Value.SetPropFlags(flagsArg.GetFlags());
    }
};

class GASObjectInterface
{
  public:
    GASObjectInterface();          // 0x0099B5D0
    virtual ~GASObjectInterface(); // 0x0099B5E0

    enum ObjectType
    {
        Object_Unknown,

        Object_BaseCharacter,

        Object_Sprite,
        Object_ASCharacter_Begin = Object_Sprite,
        Object_Button,
        Object_TextField,
        Object_Video,
        Object_ASCharacter_End = Object_Video,

        Object_ASObject,
        Object_ASObject_Begin = Object_ASObject,
        Object_Array,
        Object_String,
        Object_Number,
        Object_Boolean,
        Object_MovieClipObject,
        Object_ButtonASObject,
        Object_TextFieldASObject,
        Object_VideoASObject,
        Object_Matrix,
        Object_Point,
        Object_Rectangle,
        Object_ColorTransform,
        Object_Capabilities,
        Object_Transform,
        Object_Color,
        Object_Key,
        Object_Function,
        Object_Stage,
        Object_MovieClipLoader,
        Object_BitmapData,
        Object_LoadVars,
        Object_XML,
        Object_XMLNode,
        Object_TextFormat,
        Object_StyleSheet,
        Object_NetConnection,
        Object_NetStream,
        Object_Date,
        Object_ASObject_End = Object_Date,
        Object_AsBroadcaster
    };

    virtual const char *GetTextValue(GASEnvironment *envArg = 0) const
    {
        GUNUSED(envArg);
        return 0;
    }

    virtual ObjectType GetObjectType() const
    {
        return Object_Unknown;
    }

    struct MemberVisitor
    {
        virtual ~MemberVisitor()
        {
        }
        virtual void Visit(const GASString &name, const GASValue &val, UByte flags) = 0;
    };

    enum VisitMemberFlags
    {
        VisitMember_Prototype = 0x01,
        VisitMember_ChildClips = 0x02,
        VisitMember_DontEnum = 0x04
    };

    virtual bool SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                           const GASPropFlags &flags = GASPropFlags()) = 0;
    virtual bool SetMember(GASEnvironment *penv, const GASValue &name, const GASValue &val,
                           const GASPropFlags &flags = GASPropFlags()) = 0;
    virtual bool GetMember(GASEnvironment *penv, const GASString &name, GASValue *val) = 0;
    virtual bool GetMember(GASEnvironment *penv, const GASValue &name, GASValue *val) = 0;
    virtual bool FindMember(GASStringContext *psc, const GASString &name, GASMember *pmember) = 0;
    virtual bool DeleteMember(GASStringContext *psc, const GASString &name) = 0;
    virtual bool SetMemberFlags(GASStringContext *psc, const GASString &name, const UByte flags) = 0;
    virtual void VisitMembers(GASStringContext *psc, MemberVisitor *pvisitor, UInt visitFlags = 0) const = 0;
    virtual bool HasMember(GASStringContext *psc, const GASString &name, bool inclPrototypes) = 0;

    virtual bool SetMemberRaw(GASStringContext *psc, const GASString &name, const GASValue &val,
                              const GASPropFlags &flags = GASPropFlags()) = 0;
    virtual bool GetMemberRaw(GASStringContext *psc, const GASString &name, GASValue *val) = 0;

    bool SetMemberRaw(GASStringContext *scArg, const char *nameArg, const GASValue &valArg)
    {
        return SetMemberRaw(scArg, GASString(scArg->CreateString(nameArg)), valArg);
    }
    bool SetConstMemberRaw(GASStringContext *scArg, const char *nameArg, const GASValue &valArg)
    {
        return SetMemberRaw(scArg, GASString(scArg->CreateConstString(nameArg)), valArg);
    }
    bool SetConstMemberRaw(GASStringContext *scArg, const char *nameArg, const GASValue &valArg,
                           const GASPropFlags &flagsArg)
    {
        return SetMemberRaw(scArg, GASString(scArg->CreateConstString(nameArg)), valArg, flagsArg);
    }
    bool GetConstMemberRaw(GASStringContext *scArg, const char *nameArg, GASValue *valArg)
    {
        return GetMemberRaw(scArg, GASString(scArg->CreateConstString(nameArg)), valArg);
    }

    GINLINE static bool IsTypeASCharacter(ObjectType t)
    {
        return (t >= Object_ASCharacter_Begin) && (t <= Object_ASCharacter_End);
    }
    GINLINE static bool IsTypeASObject(ObjectType t)
    {
        return (t >= Object_ASObject_Begin) && (t <= Object_ASObject_End);
    }

    GINLINE bool IsASCharacter() const
    {
        return IsTypeASCharacter(GetObjectType());
    }
    GINLINE bool IsASObject() const
    {
        return IsTypeASObject(GetObjectType());
    }
    GINLINE bool IsSprite() const
    {
        return GetObjectType() == Object_Sprite;
    }
    GINLINE bool IsFunction() const
    {
        return GetObjectType() == Object_Function;
    }

    GFxASCharacter *ToASCharacter(); // 0x0099AD70
    GASObject *ToASObject();
    GFxSprite *ToSprite();               // 0x0099ADB0
    virtual GASFunctionRef ToFunction(); // 0x0099ADD0

    const GFxASCharacter *ToASCharacter() const;
    const GASObject *ToASObject() const;
    const GFxSprite *ToSprite() const;

    virtual void Set__proto__(GASStringContext *psc, GASObject *protoObj) = 0;

    inline GASObject *Get__proto__()
    {
        return pProto;
    }

    void Set__constructor__(GASStringContext *scArg,
                            const GASFunctionRef &ctorFuncArg); // 0x009317B0

    virtual GASFunctionRef Get__constructor__(GASStringContext *scArg) // 0x009203E0
    {
        GASValue valVar;
        if (GetMemberRaw(scArg, scArg->GetBuiltin(GASBuiltin___constructor__), &valVar))
            return valVar.ToFunction(0);
        return 0;
    }

    void Set_constructor(GASStringContext *scArg, const GASFunctionRef &ctorFuncArg)
    {
        SetMemberRaw(scArg, scArg->GetBuiltin(GASBuiltin_constructor), GASValue(ctorFuncArg),
                     GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_DontEnum);
    }

    GASFunctionRef Get_constructor(GASStringContext *scArg)
    {
        GASValue valVar;
        if (GetMemberRaw(scArg, scArg->GetBuiltin(GASBuiltin_constructor), &valVar))
            return valVar.ToFunction();
        return 0;
    }

    virtual bool IsSuper() const
    {
        return false;
    }
    virtual bool IsBuiltinPrototype() const
    {
        return false;
    }

    virtual void AddInterface(GASStringContext *scArg, int indexArg, GASFunctionObject *ctorArg)
    {
        GUNUSED3(scArg, indexArg, ctorArg);
    }

    virtual bool InstanceOf(GASEnvironment *, const GASObject *rototypeArg, bool inclInterfacesArg = true) const
    {
        GUNUSED2(rototypeArg, inclInterfacesArg);
        return false;
    }

    virtual bool Watch(GASStringContext *scArg, const GASString &ropArg, const GASFunctionRef &callbackArg,
                       const GASValue &userDataArg)
    {
        GUNUSED4(scArg, ropArg, callbackArg, userDataArg);
        return false;
    }
    virtual bool Unwatch(GASStringContext *scArg, const GASString &ropArg)
    {
        GUNUSED2(scArg, ropArg);
        return false;
    }

    GASObject *FindOwner(GASStringContext *psc, const GASString &name);

  protected:
    GPtr<GASObject> pProto;
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
    void Init();

  public:
    struct Watchpoint
    {
        GASFunctionRef Callback;
        GASValue UserData;
    };

    typedef GASStringHash<GASMember> MemberHash;
    typedef GASStringHash<Watchpoint> WatchpointHash;

    MemberHash Members;
    GASFunctionRef ResolveHandler;

    WatchpointHash *pWatchpoints;

    bool ArePropertiesSet;
    bool IsListenerSet;

    GASObject(GASStringContext *psc = 0);               // 0x0099CBE0
    GASObject(GASStringContext *psc, GASObject *proto); // 0x0099CC40
    GASObject(GASEnvironment *pEnv);                    // 0x0099CCA0

    virtual ~GASObject()
    {
        if (pWatchpoints)
            delete pWatchpoints;
    }

    virtual const char *GetTextValue(GASEnvironment *envArg = 0) const
    {
        GUNUSED(envArg);
        return NULL;
    }

    virtual bool SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                           const GASPropFlags &flags = GASPropFlags()); // 0x0099D7D0
    virtual bool SetMember(GASEnvironment *penv, const GASValue &name, const GASValue &val,
                           const GASPropFlags &flags = GASPropFlags());                               // 0x0099AE10
    virtual bool GetMember(GASEnvironment *penv, const GASString &name, GASValue *val);               // 0x009C7860
    virtual bool GetMember(GASEnvironment *penv, const GASValue &name, GASValue *val);                // 0x0099AE60
    virtual bool FindMember(GASStringContext *psc, const GASString &name, GASMember *pmember);        // 0x0099D240
    virtual bool DeleteMember(GASStringContext *psc, const GASString &name);                          // 0x0099CD30
    virtual bool SetMemberFlags(GASStringContext *psc, const GASString &name, const UByte flags);     // 0x0099D290
    virtual void VisitMembers(GASStringContext *psc, MemberVisitor *pvisitor, UInt visitFlags) const; // 0x0099BE70
    virtual bool HasMember(GASStringContext *psc, const GASString &name, bool inclPrototypes);        // 0x0099C840

    virtual bool SetMemberRaw(GASStringContext *psc, const GASString &name, const GASValue &val,
                              const GASPropFlags &flags = GASPropFlags());                  // 0x0099D040
    virtual bool GetMemberRaw(GASStringContext *psc, const GASString &name, GASValue *val); // 0x0099C5A0

    virtual ObjectType GetObjectType() const
    {
        return Object_ASObject;
    }

    void Clear()
    {
        Members.clear();
        pProto = 0;
    }

    virtual void Set__proto__(GASStringContext *scArg, GASObject *rotoObjArg) // 0x00920440
    {
        if (!pProto)
            SetMemberRaw(scArg, scArg->GetBuiltin(GASBuiltin___proto__), GASValue(GASValue::UNSET),
                         GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_DontEnum);
        pProto = rotoObjArg;
    }

    virtual void SetValue(GASEnvironment *penv, const GASValue &);
    virtual GASValue GetValue() const; // 0x0099AE00

    virtual bool InstanceOf(GASEnvironment *penv, const GASObject *prototype,
                            bool inclInterfaces = true) const;                        // 0x0099B640
    virtual bool DoesImplement(GASEnvironment *, const GASObject *rototypeArg) const // 0x00920690
    {
        return this == rototypeArg;
    }

    virtual bool Watch(GASStringContext *psc, const GASString &prop, const GASFunctionRef &callback,
                       const GASValue &userData);                       // 0x0099DC90
    virtual bool Unwatch(GASStringContext *psc, const GASString &prop); // 0x0099D320
    bool InvokeWatchpoint(GASEnvironment *penv, const GASString &prop, const GASValue &newVal, GASValue *resultVal);

    virtual GFxASCharacter *GetASCharacter()
    {
        return 0;
    }
    virtual const GFxASCharacter *GetASCharacter() const
    {
        return 0;
    }
};

class GASFunctionObject : public GASObject
{
    friend class GASFunctionProto;
    friend class GASFunctionCtorFunction;

  protected:
    GASFunctionObject(GASStringContext *psc = 0); // 0x009817E0

  public:
    virtual ~GASFunctionObject();

    virtual ObjectType GetObjectType() const
    {
        return Object_Function;
    }
    virtual GASFunctionRef ToFunction(); // 0x00980DE0

    virtual GASEnvironment *GetEnvironment(const GASFnCall &fn, GPtr<GFxASCharacter> *ptargetCh) = 0;
    virtual void Invoke(const GASFnCall &fn, GASLocalFrame *localFrame, const char *pmethodName = 0) = 0;
    virtual bool IsNull() const = 0;
    virtual bool operator==(const GASFunctionObject &f) const = 0;
    bool operator!=(const GASFunctionObject &f) const
    {
        return !operator==(f);
    }
    virtual bool IsCFunction() const
    {
        return false;
    }
    virtual bool IsAsFunction() const
    {
        return false;
    }
    virtual GASObject *CreateNewObject(GASEnvironment *) const
    {
        return 0;
    }
    virtual int GetNumArgs() const = 0;

    void SetProtoAndCtor(GASStringContext *psc, GASObject *pprototype);
};

class GASCFunctionObject : public GASFunctionObject
{
    friend class GASFunctionRefBase;

  protected:
    GASCFunctionPtr pFunction;

  public:
    GASCFunctionObject(GASStringContext *psc = 0);                                                  // 0x00981860
    GASCFunctionObject(GASEnvironment *penv); // the same code as the GASStringContext one (0x00981860)
    GASCFunctionObject(GASStringContext *psc, GASObject *pprototype, GASCFunctionPtr func) throw(); // 0x00981890
    GASCFunctionObject(GASCFunctionPtr func);                                                       // 0x00981920
    virtual ~GASCFunctionObject();

    virtual GASEnvironment *GetEnvironment(const GASFnCall &fn, GPtr<GFxASCharacter> *ptargetCh); // 0x00980B60
    virtual void Invoke(const GASFnCall &fn, GASLocalFrame *localFrame,
                        const char *pmethodName = 0) throw();  // 0x00981090
    virtual bool IsNull() const;                               // 0x009206B0
    virtual bool operator==(const GASFunctionObject &f) const; // 0x00980B70
    virtual bool IsCFunction() const
    {
        return true;
    }
    virtual int GetNumArgs() const
    {
        return -1;
    }
};

class GASAsFunctionObject : public GASFunctionObject
{
  public:
    struct ArgSpec
    {
        int Register;
        GASString Name;

        ArgSpec(int rArg, const GASString &nArg) : Register(rArg), Name(nArg)
        {
        }
        ArgSpec(const ArgSpec &sArg) : Register(sArg.Register), Name(sArg.Name)
        {
        }
    };

  private:
    GWeakPtr<GFxMovieRoot> pRoot;
    GPtr<GFxCharacterHandle> TargetHandle;
    GPtr<GASActionBuffer> pActionBuffer;
    GTL::garray<GASWithStackEntry> WithStack;
    int StartPc;
    int Length;
    GTL::garray_cc<ArgSpec> Args;
    UInt16 Function2Flags;
    UByte ExecType;
    UByte LocalRegisterCount;

  public:
    GASAsFunctionObject(GASEnvironment *penv, GASActionBuffer *ab, int start, int length,
                        const GTL::garray<GASWithStackEntry> &withStack, int execType) throw(); // 0x00981970
    virtual ~GASAsFunctionObject() throw();

    virtual GASEnvironment *GetEnvironment(const GASFnCall &fn, GPtr<GFxASCharacter> *ptargetCh) throw(); // 0x009811A0
    virtual void Invoke(const GASFnCall &fn, GASLocalFrame *localFrame,
                        const char *pmethodName = 0) throw(); // 0x00981B70
    virtual bool IsNull() const
    {
        return false;
    }
    virtual bool operator==(const GASFunctionObject &f) const
    {
        return false;
    }
    virtual bool IsAsFunction() const
    {
        return true;
    }
    virtual GASObject *CreateNewObject(GASEnvironment *penv) const throw(); // 0x00981AA0
    GFxASCharacter *GetTargetCharacter() throw();
    virtual int GetNumArgs() const
    {
        return (int)Args.size();
    }

    const ArgSpec &AddArg(int argReg, const GASString &name); // 0x00935CC0
    void SetLocalRegisterCount(UByte count)
    {
        LocalRegisterCount = count;
    }
    void SetFunction2Flags(UInt16 flags)
    {
        Function2Flags = flags;
    }
    void SetLength(int len)
    {
        // HACK(0x0093DF70): keeps 0x00943490 and 0x009700C0 matching after this header change (symbol numbering)
        GASSERT(len >= 0);
        Length = len;
    }
};

class GASObjectCtorFunction : public GASCFunctionObject
{
    static const GASNameFunction StaticFunctionTable[];

    static void RegisterClass(const GASFnCall &fn); // 0x0099B460

  public:
    GASObjectCtorFunction(GASStringContext *psc); // 0x0099D600

    virtual GASObject *CreateNewObject(GASEnvironment *) const
    {
        return 0;
    }
};

class GASFunctionCtorFunction : public GASCFunctionObject
{
  public:
    GASFunctionCtorFunction(GASStringContext *psc); // 0x009825B0

    static void GlobalCtor(const GASFnCall &fn); // 0x00982560

    virtual GASObject *CreateNewObject(GASEnvironment *) const
    {
        return new GASCFunctionObject();
    }
};

#endif
