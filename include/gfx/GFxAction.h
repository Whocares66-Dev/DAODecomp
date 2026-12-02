#ifndef INC_GFXACTION_H
#define INC_GFXACTION_H
#include "NoWinClassMacros.h"

#include "gfx/GFxActionTypes.h"

#include "gfx/GFxValue.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxFunction.h"
#include "gfx/GASUnknown_00934B50.h"

#if !defined(GFC_OS_SYMBIAN) && !defined(GFC_CC_RENESAS) && !defined(GFC_OS_PS2)
#include <wchar.h>
#endif

class GASLocalFrame;
class GASEnvironment;
class GASGlobalContext;

class GFxStream;
class GFxASCharacter;
class GFxMovieRoot;
class GFxCharacter;

class GFxDisasm
{
    GFxLog *pLog;
    GFxLog::LogMessageType MsgType;

  public:
    GFxDisasm(GFxLog *logArg, GFxLog::LogMessageType msgTypeArg)
    {
        pLog = logArg;
        MsgType = msgTypeArg;
    }

    void Log(const char *fmtArg, ...)
    {
        va_list argListVar;
        va_start(argListVar, fmtArg);
        if (pLog) // 0x0092FCD0 tests it
            pLog->LogMessageVarg(MsgType, fmtArg, argListVar);
        va_end(argListVar);
    }

    void LogDisasm(const unsigned char *InstructionData);
};

class GFxActionLogger : public GFxLogBase<GFxActionLogger>
{
    GFxLog *pLog;
    bool VerboseAction;
    bool VerboseActionErrors;
    bool UseSuffix;
    char *LogSuffix;

  public:
    GFxActionLogger(GFxCharacter *ptarget, const GFxString &suffixStr = "");

    GFxLog *GetLog() const
    {
        return pLog;
    }
    bool IsVerboseAction() const
    {
        return VerboseAction;
    }
    bool IsVerboseActionErrors() const
    {
        return VerboseActionErrors;
    }
    void LogScriptMessageVarg(LogMessageType messageType, const char *pfmt, va_list argList);
    void LogScriptError(const char *pfmt, ...);
    void LogScriptWarning(const char *pfmt, ...);
    void LogScriptMessage(const char *pfmt, ...);

    GINLINE void LogDisasm(const unsigned char *instructionData);
};

class GASLocalFrame : public GRefCountBase<GASLocalFrame>
{
  public:
    GASStringHash<GASValue> Variables;
    GPtr<GASLocalFrame> PrevFrame;
    GASObjectInterface *SuperThis;
    GTL::ghash<GASFunctionObject *, int> LocallyDeclaredFuncs;
    GASEnvironment *CallEnv;
    int CallNArgs;
    int CallFirstArgBottomIndex;
    GASValue CallValue0;
    GASValue CallValue1;

    GASLocalFrame() : SuperThis(0), CallEnv(0), CallNArgs(0), CallFirstArgBottomIndex(0)
    {
    }
    ~GASLocalFrame(); // 0x00938F40

    void ReleaseFramesForLocalFuncs();
    const GASValue *GetArg(int index) const; // 0x00933DD0
};

#ifdef GFC_BUILD_DEBUG
#define GFX_DEF_STACK_PAGE_SIZE 8
#else
#define GFX_DEF_STACK_PAGE_SIZE 32
#endif

template <class T, int DefPageSize = GFX_DEF_STACK_PAGE_SIZE> class GASPagedStack : public GNewOverrideBase
{

    T *pCurrent;
    T *pPageStart;
    T *pPageEnd;
    T *pPrevPageTop;

    struct Page
    {
        T Values[DefPageSize];
        Page *pNext;
    };

    GTL::garray<Page *> Pages;

    Page *pReserved;

    Page *NewPage()
    {
        Page *p;
        if (pReserved)
        {
            p = pReserved;
            pReserved = p->pNext;
        }
        else
        {
            p = (Page *)GALLOC(sizeof(Page));
        }
        return p;
    }

    void ReleasePage(Page *ppage)
    {
        ppage->pNext = pReserved;
        pReserved = ppage;
    }

    void PushPage()
    {
        GASSERT(pCurrent == pPageEnd);

        Page *pnewPage = NewPage();
        if (pnewPage)
        {
            Pages.push_back(pnewPage);

            pPrevPageTop = pPageEnd - 1;

            pPageStart = pnewPage->Values;
            pPageEnd = pPageStart + DefPageSize;
            pCurrent = pPageStart;
        }
        else
        {

            pCurrent--;
        }
    }

    void PopPage()
    {
        GASSERT(pCurrent < pPageStart);

        if (Pages.size() > 1)
        {
            ReleasePage(Pages.back());
            Pages.pop_back();

            Page *ppage = Pages.back();

            pPageStart = ppage->Values;
            pPageEnd = pPageStart + DefPageSize;
            pCurrent = pPageEnd - 1;

            if (Pages.size() > 1)
            {
                pPrevPageTop = Pages[Pages.size() - 2]->Values + DefPageSize - 1;
            }
            else
            {

                pPrevPageTop = pPageStart;
            }
        }
        else
        {

            pCurrent++;
            GTL::gconstruct<T>(pCurrent);
        }
    }

  public:
    GASPagedStack() : Pages(), pReserved(0)
    {

        Page *ppage = NewPage();
        GASSERT(ppage);

        Pages.reserve(15);
        Pages.push_back(ppage);
        pPageStart = ppage->Values;
        pPageEnd = pPageStart + DefPageSize;
        pCurrent = pPageStart;
        pPrevPageTop = pCurrent;
        GTL::gconstruct<T>(pCurrent);
    }

    ~GASPagedStack()
    {

        Pop(TopIndex());

        pCurrent->~T();
        ReleasePage(Pages.back());

        while (pReserved)
        {
            Page *pnext = pReserved->pNext;
            GFREE(pReserved);
            pReserved = pnext;
        }
    }

    void Reset()
    {

        Pop(TopIndex());
        pCurrent->~T();
        Page *ppage = Pages.back();

        pPageStart = ppage->Values;
        pPageEnd = pPageStart + DefPageSize;
        pCurrent = pPageStart;
        pPrevPageTop = pCurrent;
        GTL::gconstruct<T>(pCurrent);
    }

    inline T *Top0() const
    {
        return pCurrent;
    }

    inline T *Top1() const
    {
        return (pCurrent > pPageStart) ? (pCurrent - 1) : pPrevPageTop;
    }

    template <class V> inline void Push(const V &val)
    {
        pCurrent++;
        if (pCurrent >= pPageEnd)
        {

            PushPage();
        }

        GTL::gconstruct_alt<T, V>(pCurrent, val);
    }

    inline void Pop1()
    {
        pCurrent->~T();
        pCurrent--;
        if (pCurrent < pPageStart)
        {

            PopPage();
        }
    }

    inline void Pop2()
    {
        if ((pCurrent - 2) < pPageStart)
            Pop(2);
        else
        {
            pCurrent->~T();
            pCurrent--;
            pCurrent->~T();
            pCurrent--;
        }
    }

    void Pop3()
    {
        if ((pCurrent - 3) < pPageStart)
            Pop(3);
        else
        {
            pCurrent->~T();
            pCurrent--;
            pCurrent->~T();
            pCurrent--;
            pCurrent->~T();
            pCurrent--;
        }
    }

    void Pop(UInt n)
    {
        while (n > 0)
        {
            Pop1();
            n--;
        }
    }

    inline UInt TopIndex() const
    {
        return (((UInt)Pages.size() - 1) * DefPageSize) + (UInt)(pCurrent - pPageStart);
    }

    T *Top(UInt offset) const
    {

        T *p = 0;
        UInt topIndex = TopIndex();

        if (offset <= topIndex)
        {
            const UInt absidx = topIndex - offset;
            const UInt pageidx = absidx / DefPageSize;
            const UInt idx = absidx % DefPageSize;
            p = &Pages[pageidx]->Values[idx];
        }
        return p;
    }

    T *Bottom(UInt offset) const
    {
        T *p = 0;

        if (offset <= TopIndex())
        {
            const UInt pageidx = offset / DefPageSize;
            const UInt idx = offset % DefPageSize;
            p = &Pages[pageidx]->Values[idx];
        }
        return p;
    }
};

class GASEnvironment : public GFxLogBase<GASEnvironment>, public GNewOverrideBase
{
    friend class GASActionBuffer;

  public:
    enum RecursionType
    {
        RG_ToString = 0,
        RG_ValueOf = 1,

        RG_Count,
        MAX_RECURSION_LEVEL = 256
    };

  protected:
    GASPagedStack<GASValue> Stack;
    GASValue GlobalRegister[4];
    GTL::garray<GASValue> LocalRegister;
    GFxASCharacter *Target;

    mutable GASStringContext StringContext;
    bool IsInvalidTarget;

    GASPagedStack<GPtr<GASFunctionObject> > CallStack;

    GFxActionLogger *pASLogger;

    struct RecursionDescr
    {
        int CurLevel;
        int MaxRecursionLevel;

        RecursionDescr(int maxRecursionLevelArg) : CurLevel(1), MaxRecursionLevel(maxRecursionLevelArg)
        {
        }
    };

    typedef GTL::ghash_uncached<const void *, RecursionDescr, GTL::gidentity_hash<const void *> > RecursionGuardHash;

    GTL::garray<RecursionGuardHash> RecursionGuards;
    GTL::garray<GASUnknown_00934B50> unkB4;
    GASValue unkC0;
    int unkD0;
    char unkD4;

  public:
    GTL::garray<GPtr<GASLocalFrame> > LocalFrames;

    GASEnvironment();          // 0x0096C750
    virtual ~GASEnvironment(); // 0x0096C7F0

    void SetTarget(GFxASCharacter *ptarget);        // 0x00930C50
    void SetInvalidTarget(GFxASCharacter *ptarget); // 0x00930C70

    void SetTargetOnConstruct(GFxASCharacter *ptarget);
    inline bool IsTargetValid() const
    {
        return !IsInvalidTarget;
    }

    inline GFxASCharacter *GetTarget() const
    {
        GASSERT(Target);
        return Target;
    }

    GFxLog *GetLog() const;
    bool IsVerboseAction() const;
    virtual bool IsVerboseActionErrors() const;

    void LogScriptError(const char *pfmt, ...) const; // 0x009333D0
    void LogScriptWarning(const char *pfmt, ...) const;
    void LogScriptMessage(const char *pfmt, ...) const;
    void SetASLogger(GFxActionLogger *asLoggerArg)
    {
        pASLogger = asLoggerArg;
    }
    GFxActionLogger *GetASLogger()
    {
        return pASLogger;
    }

    bool CheckExtensions() const;

    GFxMovieRoot *GetMovieRoot() const;
    inline UInt GetVersion() const
    {
        return StringContext.GetVersion();
    }
    inline bool IsCaseSensitive() const
    {
        return StringContext.IsCaseSensitive();
    }

    inline GASGlobalContext *GetGC() const
    {
        return StringContext.pContext;
    }

    inline GASStringContext *GetSC() const
    {
        return &StringContext;
    }

    inline GPtr<GASObject> GetPrototype(GASBuiltinType type) const;

    inline const GASString &GetBuiltin(GASBuiltinType btype) const;
    inline GASString CreateConstString(const char *pstr) const;
    inline GASString CreateString(const char *pstr) const;
    inline GASString CreateString(const wchar_t *pwstr) const;
    inline GASString CreateString(const char *pstr, size_t length) const;
    inline GASString CreateString(const GFxString &str) const;

    template <class V> inline void Push(const V &val)
    {
        Stack.Push(val);
    }
    inline void Drop1()
    {
        Stack.Pop1();
    }
    inline void Drop2()
    {
        Stack.Pop2();
    }
    inline void Drop3()
    {
        Stack.Pop3();
    }
    inline void Drop(UInt countArg)
    {
        Stack.Pop(countArg);
    }
    inline GASValue &Top()
    {
        return *Stack.Top0();
    }
    inline GASValue &Top1()
    {
        return *Stack.Top1();
    }
    inline GASValue &Top(UInt distArg)
    {
        return *Stack.Top(distArg);
    }
    inline GASValue &Bottom(UInt indexArg)
    {
        return *Stack.Bottom(indexArg);
    }
    inline int GetTopIndex() const
    {
        return int(Stack.TopIndex());
    }

    enum ExcludeFlags
    {
        IgnoreLocals = 0x1,
        IgnoreContainers = 0x2,
        NoLogOutput = 0x4
    };

    struct GetVarParams
    {
        const GASString *pVarName;
        GASValue *pResult;
        const GTL::garray<GASWithStackEntry> *pWithStack;
        GFxASCharacter **ppLastTarget;
        GASValue *pOwner;
        UInt ExcludeFlags;
    };

    bool GetVariable(const GetVarParams *pparams) const;    // 0x00933650
    bool GetVariableRaw(const GetVarParams *pparams) const; // 0x0093CD50
    bool FindVariable(const GetVarParams *pparams, bool onlyTargets = false,
                      GASString *varName = 0) const; // 0x0093D340

    bool GetMember(GASObjectInterface *pobj, const GASString &name, GASValue *pval); // 0x009382C0
    bool GetMember(GASObjectInterface *pobj, const GASValue &name, GASValue *pval);  // 0x00938450
    void UnwindTryBlocks(UInt pc, int *ptryBlocksCount);                             // 0x00936110
    void PushTryBlock(const GASUnknown_00934B50 &block);                             // 0x00936C90

    bool GetVariable(const GASString &varname, GASValue *presult,
                     const GTL::garray<GASWithStackEntry> *pwithStack = NULL, GFxASCharacter **ppnewTarget = 0,
                     GASValue *powner = 0, UInt excludeFlags = 0) const;

    bool IsAvailable(const GASString &varname,
                     const GTL::garray<GASWithStackEntry> *pwithStack = NULL) const; // 0x00939720

    bool GetVariableRaw(const GASString &varname, GASValue *presult,
                        const GTL::garray<GASWithStackEntry> *pwithStack = NULL, GASValue *powner = 0,
                        UInt excludeFlags = 0) const;

    bool FindOwnerOfMember(const GASString &varname, GASValue *presult,
                           const GTL::garray<GASWithStackEntry> *pwithStack = NULL) const;

    bool FindVariable(const GASString &path, GASValue *presult, const GTL::garray<GASWithStackEntry> *pwithStack = NULL,
                      GFxASCharacter **pplastTarget = 0, GASValue *powner = 0, bool onlyTargets = false,
                      GASString *varName = 0) const;

    bool SetVariable(const GASString &path, const GASValue &val,
                     const GTL::garray<GASWithStackEntry> *pwithStack = NULL, bool doDisplayErrors = true);

    void SetVariableRaw(const GASString &path, const GASValue &val,
                        const GTL::garray<GASWithStackEntry> *pwithStack = NULL);

    void SetLocal(const GASString &varname, const GASValue &val); // 0x0093CC30
    void AddLocal(const GASString &varname, const GASValue &val);
    void DeclareLocal(const GASString &varname);

    int GetLocalFrameTop() const
    {
        return (UInt)LocalFrames.size();
    }
    void SetLocalFrameTop(UInt tArg)
    {
        GASSERT(tArg <= LocalFrames.size());
        LocalFrames.resize(tArg);
    }
    void AddFrameBarrier();

    GASLocalFrame *GetTopLocalFrame(int off = 0) const; // 0x00933850
    GASLocalFrame *CreateNewLocalFrame();               // 0x00939360
    GASUnknown_00934B50 PopTryBlock();                  // 0x00936190
    int CheckExceptions(GASActionBuffer *pactionBuffer, int pc, int *ptryBlocksCount, GASValue *retval,
                        const GTL::garray<GASWithStackEntry> &initialWithStack,
                        GASActionBuffer::ExecuteType execType); // 0x00942E40

    void AddLocalRegisters(UInt registerCountArg)
    {
        LocalRegister.resize(LocalRegister.size() + registerCountArg);
    }
    void DropLocalRegisters(UInt registerCountArg)
    {
        LocalRegister.resize(LocalRegister.size() - registerCountArg);
    }
    GASValue *LocalRegisterPtr(UInt reg); // 0x009348F0

    bool FindLocal(const GASString &varname, GASValue *pvalue) const;
    GASValue *FindLocal(const GASString &varname);
    const GASValue *FindLocal(const GASString &varname) const;

    GFxASCharacter *FindTarget(const GASString &path, UInt excludeFlags = 0) const; // 0x00934930
    GFxASCharacter *FindTargetByValue(const GASValue &val);                         // 0x00935650

    GASObject *OperatorNew(const GASFunctionRef &constructor, int nargs = 0, int argsTopOff = -1); // 0x0093A8F0
    GPtr<GASObject> OperatorNew(const GASString &className, int nargs = 0, int argsTopOff = -1);   // 0x0093ACF0
    GASObject *OperatorNewRaw(const GASString &className, int nargs = 0, int argsTopOff = -1);     // 0x0093BD20
    GASObject *OperatorNew(GASObject *ppackageObj, const GASString &className, int nargs = 0,
                           int argsTopOff = -1); // 0x0093ACF0

    GASFunctionRef GetConstructor(GASBuiltinType className); // 0x00933A40

    static bool ParsePath(GASStringContext *psc, const GASString &varPath, GASString *path, GASString *var);
    static bool IsPath(const GASString &varPath);

    void ForceReleaseLocalFrames();

    GASValue PrimitiveToTempObject(int index); // 0x0093CC80

    void CallPush(const GASFunctionObject *funcObjArg);
    inline void CallPop()
    {
        GASSERT(CallStack.TopIndex() >= 0);
        CallStack.Pop1();
    }
    inline GASValue CallTop(int offArg) const
    {
        if (CallStack.TopIndex() < (UInt)offArg)
            return GASValue(GASValue::NULLTYPE);
        else
            return GASValue(CallStack.Top(offArg)->GetPtr());
    }

    inline GASValue &GetGlobalRegister(int rArg)
    {
        GASSERT(rArg >= 0 && UInt(rArg) < sizeof(GlobalRegister) / sizeof(GlobalRegister[0]));
        return GlobalRegister[rArg];
    }
    inline const GASValue &GetGlobalRegister(int rArg) const
    {
        GASSERT(rArg >= 0 && UInt(rArg) < sizeof(GlobalRegister) / sizeof(GlobalRegister[0]));
        return GlobalRegister[rArg];
    }

    bool RecursionGuardStart(RecursionType type, const void *ptr,
                             int maxRecursionAllowed = MAX_RECURSION_LEVEL); // 0x00939400
    void RecursionGuardEnd(RecursionType type, const void *ptr);             // 0x00938CB0

    void Reset();
};

#include "GASLazyClassFactory.h"

class GASGlobalContext : public GRefCountBase<GASGlobalContext>, public GASStringBuiltinManager
{
    GTL::ghash_uncached<GASBuiltinType, GPtr<GASObject> > Prototypes;
    GASStringHash<GASFunctionRef> RegisteredClasses;
    GASStringHash<GASLazyClassFactory> LazyClasses;
    GFxMovieRoot *pMovieRoot;

  public:
    GASObject *FlashGeomPackage;
    GASObject *SystemPackage;
    GASObject *FlashExternalPackage;
    GASObject *FlashDisplayPackage;

    GASGlobalContext(GFxMovieRoot *); // 0x0093BF20
    ~GASGlobalContext();              // 0x00939530

    GFxMovieRoot *GetMovieRoot() const
    {
        return pMovieRoot;
    }

    GPtr<GASObject> pGlobal;

    Bool3W GFxExtensions;

    GASStringHash<SByte> StandardMemberMap;

    void GetPrototype(GPtr<GASObject> *objPtrArg, GASBuiltinType typeArg) const
    {
        Prototypes.get(typeArg, objPtrArg);
    }

    GPtr<GASObject> GetPrototype(GASBuiltinType typeArg) const; // 0x00939640
    GASObject *FUN_00939590(const GASString &className) const;  // 0x00939590
    void SetPrototype(GASBuiltinType typeArg, GPtr<GASObject> objPtrArg)
    {
        Prototypes.set(typeArg, objPtrArg);
    }

    bool RegisterClass(GASStringContext *psc, const GASString &className, const GASFunctionRef &ctorFunction);
    bool UnregisterClass(GASStringContext *psc, const GASString &className);
    bool FindRegisteredClass(GASStringContext *psc, const GASString &className, GASFunctionRef *pctorFunction);
    void UnregisterAllClasses();

    static void EscapeWithMask(const char *psrc, UPInt length, GFxString *pescapedStr,
                               const UInt *escapeMask); // 0x009309B0
    static void EscapePath(const char *psrc, UPInt length, GFxString *pescapedStr);
    static void Escape(const char *psrc, UPInt length, GFxString *pescapedStr);
    static void Unescape(const char *psrc, UPInt length, GFxString *punescapedStr); // 0x00930B10

    static GASObject *AddPackage(GASStringContext *psc, GASObject *pparent, GASObject *objProto,
                                 const char *const packageName);

    GASString FindClassName(GASStringContext *psc, GASObjectInterface *iobj);
    GASString FindClassName(GASEnvironment *penv, GASObjectInterface *iobj);

    inline bool CheckExtensions() const
    {
        return GFxExtensions.IsTrue();
    }

  protected:
    void InitStandardMembers();
    void FUN_0093AD80(GASStringContext *sc, GASObject *package); // 0x0093AD80
    void FUN_0093AE20(GASStringContext *sc, GASObject *package); // 0x0093AE20
    void FUN_0093AEC0(GASStringContext *sc, GASObject *package); // 0x0093AEC0
    void FUN_0093AF60(GASStringContext *sc, GASObject *package); // 0x0093AF60
    void FUN_0093B000(GASStringContext *sc, GASObject *package); // 0x0093B000
    void FUN_0093B0A0(GASStringContext *sc, GASObject *package); // 0x0093B0A0
    void FUN_0093B140(GASStringContext *sc, GASObject *package); // 0x0093B140
    void FUN_0093B1E0(GASStringContext *sc, GASObject *package); // 0x0093B1E0
    void FUN_0093B280(GASStringContext *sc, GASObject *package); // 0x0093B280
    void FUN_0093B320(GASStringContext *sc, GASObject *package); // 0x0093B320
    void FUN_0093B3C0(GASStringContext *sc, GASObject *package); // 0x0093B3C0
    void FUN_0093B460(GASStringContext *sc, GASObject *package); // 0x0093B460
    void FUN_0093B500(GASStringContext *sc, GASObject *package); // 0x0093B500
    void FUN_0093B5A0(GASStringContext *sc, GASObject *package); // 0x0093B5A0
    void FUN_0093B640(GASStringContext *sc, GASObject *package); // 0x0093B640
    void FUN_0093B6E0(GASStringContext *sc, GASObject *package); // 0x0093B6E0
    void FUN_0093B780(GASStringContext *sc, GASObject *package); // 0x0093B780
    void FUN_0093B820(GASStringContext *sc, GASObject *package); // 0x0093B820
    void FUN_0093B8C0(GASStringContext *sc, GASObject *package); // 0x0093B8C0
    void FUN_0093B960(GASStringContext *sc, GASObject *package); // 0x0093B960
    void FUN_0093BA00(GASStringContext *sc, GASObject *package); // 0x0093BA00
    void FUN_0093BAA0(GASStringContext *sc, GASObject *package); // 0x0093BAA0
    void FUN_0093BB40(GASStringContext *sc, GASObject *package); // 0x0093BB40
    void FUN_0093BBE0(GASStringContext *sc, GASObject *package); // 0x0093BBE0
    void FUN_0093BC80(GASStringContext *sc, GASObject *package); // 0x0093BC80
  public:
    // Registers StyleSheet as a class created on first use (LazyClasses) and
    // names it in package.
    void FUN_00928B10(GASStringContext *sc, GASObject *package); // 0x00928B10
};

inline const GASString &GASEnvironment::GetBuiltin(GASBuiltinType btypeArg) const
{
    return (const GASString &)GetGC()->GetBuiltinNodeHolder(btypeArg);
}
inline GASString GASEnvironment::CreateString(const char *strArg) const
{
    return GetGC()->CreateString(strArg);
}
inline GASString GASEnvironment::CreateString(const wchar_t *wstrArg) const
{
    return GetGC()->CreateString(wstrArg);
}
inline GASString GASEnvironment::CreateConstString(const char *strArg) const
{
    return GetGC()->CreateConstString(strArg);
}
inline GASString GASEnvironment::CreateString(const char *strArg, size_t lengthArg) const
{
    return GetGC()->CreateString(strArg, lengthArg);
}
inline GASString GASEnvironment::CreateString(const GFxString &strArg) const
{
    return GetGC()->CreateString(strArg);
}
inline GPtr<GASObject> GASEnvironment::GetPrototype(GASBuiltinType typeArg) const
{
    return GetGC()->GetPrototype(typeArg);
}
inline bool GASEnvironment::CheckExtensions() const
{
    return GetGC()->CheckExtensions();
}

inline const GASString &GASStringContext::GetBuiltin(GASBuiltinType btypeArg) const
{
    return (const GASString &)pContext->GetBuiltinNodeHolder(btypeArg);
}
inline GASString GASStringContext::CreateConstString(const char *strArg) const
{
    return pContext->CreateConstString(strArg);
}
inline GASString GASStringContext::CreateString(const char *strArg) const
{
    return pContext->CreateString(strArg);
}
inline GASString GASStringContext::CreateString(const wchar_t *wstrArg) const
{
    return pContext->CreateString(wstrArg);
}
inline GASString GASStringContext::CreateString(const char *strArg, size_t lengthArg) const
{
    return pContext->CreateString(strArg, lengthArg);
}
inline GASString GASStringContext::CreateString(const GFxString &strArg) const
{
    return pContext->CreateString(strArg);
}
inline bool GASStringContext::CompareConstString_CaseCheck(const GASString &str1Arg, const char *str2Arg)
{
    return CreateConstString(str2Arg).Compare_CaseCheck(str1Arg, IsCaseSensitive());
}
inline bool GASStringContext::CompareConstString_CaseInsensitive(const GASString &str1Arg, const char *str2Arg)
{
    return CreateConstString(str2Arg).Compare_CaseCheck(str1Arg, false);
}

bool GAS_InvokeParsed(const char *pmethodName, GASValue *presult, GASObjectInterface *pthisPtr, GASEnvironment *penv,
                      const char *pmethodArgFmt, va_list args);
bool GAS_InvokeParsed(const GASValue &method, GASValue *presult, GASObjectInterface *pthisPtr, GASEnvironment *penv,
                      const char *pmethodArgFmt, va_list args, const char *pmethodName); // 0x009376C0

bool GAS_Invoke(const GASValue &method, GASValue *presult, GASObjectInterface *pthisPtr, GASEnvironment *penv,
                int nargs, int firstArgBottomIndex);

bool GAS_Invoke(const GASValue &method, GASValue *presult, GASObjectInterface *pthisPtr, GASEnvironment *penv,
                int nargs, int firstArgBottomIndex, const char *pmethodName); // 0x00934040

bool GAS_Invoke(const GASValue &method, GASValue *presult, const GASValue &thisPtr, GASEnvironment *penv, int nargs,
                int firstArgBottomIndex);

bool GAS_Invoke(const GASValue &method, GASValue *presult, const GASValue &thisPtr, GASEnvironment *penv, int nargs,
                int firstArgBottomIndex, const char *pmethodName); // 0x00934120

UInt32 GAS_GetRandomNumber(GFxMovieRoot *proot); // 0x00931890

bool GAS_Invoke(const char *pmethodName, GASValue *presult, GASObjectInterface *pthis, GASEnvironment *penv,
                int numArgs, int firstArgBottomIndex);

inline bool GAS_Invoke0(const GASValue &methodArg, GASValue *resultArg, GASObjectInterface *thisArg,
                        GASEnvironment *envArg)
{
    return GAS_Invoke(methodArg, resultArg, thisArg, envArg, 0, envArg->GetTopIndex() + 1, NULL);
}

#ifdef GFC_OS_WIN32
#define snprintf _snprintf
#endif

#ifdef GFC_OS_SYMBIAN
#include <stdarg.h>

static inline int snprintf(char *out, int n, const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int ret = gfc_vsprintf(out, fmt, args);
    va_end(args);
    return ret;
}
#endif

#endif
