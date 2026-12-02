#ifndef INC_GFXFUNCTION_H
#define INC_GFXFUNCTION_H

#include "GFxActionTypes.h"

class GASFunctionDef;
class GASCFunctionDef;
class GASAsFunctionDef;
class GASFunctionRefBase;
class GASFunctionRef;
class GASFunctionWeakRef;

class GASFnCall;
class GASEnvironment;
class GASActionBuffer;
class GASLocalFrame;
class GASFunctionObject;

class GASFunctionDef : public GNewOverrideBase
{
  public:
    virtual ~GASFunctionDef()
    {
    }

    virtual void Invoke(const GASFnCall &fn, GASLocalFrame *, GASEnvironment *) = 0;
    virtual bool operator==(const GASFunctionDef &f) const = 0;
    virtual bool operator!=(const GASFunctionDef &f) const = 0;
    virtual GASEnvironment *GetEnvironment(const GASFnCall &fn, GPtr<GFxASCharacter> *ptargetCh) = 0;

    virtual bool IsNull() const
    {
        return true;
    }
    virtual bool IsCFunction() const
    {
        return false;
    }
    virtual bool IsAsFunction() const
    {
        return false;
    }
};

class GASCFunctionDef : public GASFunctionDef
{
  protected:
    GASCFunctionPtr pFunction;

  public:
    GASCFunctionDef(GASObjectInterface *prototype, GASCFunctionPtr func);
    GASCFunctionDef(GASCFunctionPtr func);

    void Invoke(const GASFnCall &fn, GASLocalFrame *, GASEnvironment *);
    bool operator==(const GASFunctionDef &f) const;
    bool operator!=(const GASFunctionDef &f) const;
    GASEnvironment *GetEnvironment(const GASFnCall &fn, GPtr<GFxASCharacter> *ptargetCh);

    virtual bool IsCFunction() const
    {
        return true;
    }
    virtual bool IsNull() const
    {
        return pFunction == 0;
    }
};

class GASAsFunctionDef : public GASFunctionDef
{
    GPtr<GASActionBuffer> pActionBuffer;
    GTL::garray<GASWithStackEntry> WithStack;
    int StartPc;
    int Length;
    void *pContextData;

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

    UByte ExecType;
    UByte LocalRegisterCount;
    UInt16 Function2Flags;
    GTL::garray_cc<ArgSpec> Args;

  public:
    GASAsFunctionDef(GASActionBuffer *ab, GASEnvironment *env, int start,
                     const GTL::garray<GASWithStackEntry> &WithStack,
                     GASActionBuffer::ExecuteType execType = GASActionBuffer::Exec_Function);
    ~GASAsFunctionDef();

    void SetExecType(GASActionBuffer::ExecuteType execTypeArg)
    {
        ExecType = (UByte)execTypeArg;
    }
    GASActionBuffer::ExecuteType GetExecType() const
    {
        return (GASActionBuffer::ExecuteType)ExecType;
    }

    bool IsFunction2() const
    {
        return ExecType == GASActionBuffer::Exec_Function2;
    }

    void SetLocalRegisterCount(UByte ctArg)
    {
        GASSERT(IsFunction2());
        LocalRegisterCount = ctArg;
    }
    void SetFunction2Flags(UInt16 flagsArg)
    {
        GASSERT(IsFunction2());
        Function2Flags = flagsArg;
    }

    class GFxASCharacter *GetTargetCharacter();

    const ArgSpec &AddArg(int argRegisterArg, const GASString &nameArg)
    {
        GASSERT(argRegisterArg == 0 || IsFunction2() == true);
        Args.resize(Args.size() + 1);
        ArgSpec &argVar = Args.back();
        argVar.Register = argRegisterArg;
        argVar.Name = nameArg;
        return argVar;
    }

    void SetLength(int lenArg)
    {
        GASSERT(lenArg >= 0);
        Length = lenArg;
    }

    void Invoke(const GASFnCall &fn, GASLocalFrame *, GASEnvironment *);

    virtual bool IsAsFunction() const
    {
        return true;
    }
    virtual bool IsNull() const
    {
        return false;
    }

    bool operator==(const GASFunctionDef &f) const;
    bool operator!=(const GASFunctionDef &f) const;
    GASEnvironment *GetEnvironment(const GASFnCall &fn, GPtr<GFxASCharacter> *ptargetCh);

    UInt GetNumArgs() const
    {
        return (UInt)Args.size();
    }
};

class GASFunctionRefBase
{
  protected:
    GASFunctionObject *Function;
    GASLocalFrame *LocalFrame;
    enum FuncRef_Flags
    {
        FuncRef_Internal = 1,
        FuncRef_Weak = 2
    };
    UByte Flags;

  public:
    void Init(GASFunctionObject *funcObj = 0, UByte flags = 0); // 0x00980BA0
    void Init(GASFunctionObject &funcObj, UByte flags = 0);
    void Init(const GASFunctionRefBase &orig, UByte flags = 0); // 0x00980E00
    void DropRefs();                                            // 0x00980BF0

    void SetLocalFrame(GASLocalFrame *localFrame, bool internal = false);

    bool IsInternal() const
    {
        return (Flags & FuncRef_Internal);
    }
    void SetInternal(bool internal = false);

    void Invoke(const GASFnCall &fn, const char *pmethodName = 0) const; // 0x00980CD0
    void operator()(const GASFnCall &fn) const;
    bool operator==(const GASFunctionRefBase &f) const;
    bool operator==(const GASCFunctionPtr f) const; // 0x00980ED0
    bool operator==(const GASFunctionDef &f) const;
    bool operator!=(const GASFunctionRefBase &f) const;
    bool operator!=(const GASCFunctionPtr f) const; // 0x00980F10
    bool operator!=(const GASFunctionDef &f) const;

    bool IsCFunction() const;
    bool IsAsFunction() const;
    bool IsNull() const
    {
        return Function == 0;
    }

    void Assign(const GASFunctionRefBase &orig); // 0x00980E50

    GINLINE GASFunctionObject *operator->()
    {
        return Function;
    }
    GINLINE GASFunctionObject *operator->() const
    {
        return Function;
    }
    GINLINE GASFunctionObject &operator*()
    {
        return *Function;
    }
    GINLINE GASFunctionObject &operator*() const
    {
        return *Function;
    }
    GINLINE GASFunctionObject *GetObjectPtr()
    {
        return Function;
    }
    GINLINE GASFunctionObject *GetObjectPtr() const
    {
        return Function;
    }
};

class GASFunctionRef : public GASFunctionRefBase
{
  public:
    inline GASFunctionRef(GASFunctionObject *funcObjArg = 0)
    {
        Init(funcObjArg);
    }
    inline GASFunctionRef(GASFunctionObject &funcObjArg)
    {
        Init(funcObjArg);
    }
    inline GASFunctionRef(const GASFunctionRefBase &origArg)
    {
        Init(origArg);
    }
    inline GASFunctionRef(const GASFunctionRef &origArg)
    {
        Init(origArg);
    }
    inline ~GASFunctionRef()
    {
        DropRefs();
    }

    inline const GASFunctionRefBase &operator=(const GASFunctionRefBase &origArg)
    {
        Assign(origArg);
        return *this;
    }
    inline const GASFunctionRef &operator=(const GASFunctionRef &origArg)
    {
        Assign(origArg);
        return *this;
    }
};

class GASFunctionWeakRef : public GASFunctionRefBase
{
  public:
    GASFunctionWeakRef(GASFunctionObject *funcObjArg = 0)
    {
        Init(funcObjArg, FuncRef_Weak);
        SetInternal(true);
    }
    GASFunctionWeakRef(const GASFunctionRefBase &origArg)
    {
        Init(origArg, FuncRef_Weak);
        SetInternal(true);
    }
    GASFunctionWeakRef(const GASFunctionWeakRef &origArg)
    {
        Init(origArg, FuncRef_Weak);
        SetInternal(true);
    }
    inline ~GASFunctionWeakRef()
    {
        DropRefs();
    }
    inline const GASFunctionRefBase &operator=(const GASFunctionRefBase &origArg)
    {
        Assign(origArg);
        return *this;
    }
    inline const GASFunctionWeakRef &operator=(const GASFunctionWeakRef &origArg)
    {
        Assign(origArg);
        return *this;
    }
};

#endif
