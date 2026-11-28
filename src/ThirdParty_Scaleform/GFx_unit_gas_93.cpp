// From src/ThirdParty_Scaleform/0x009C9720_FUN_009C9720.cpp
#include <intrin.h>
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)
struct RefObj
{
    int pad[3];
    int refs;
    void FUN_009802B0();
};
struct GASObject : GRefCountBase<GASObject>, GASObjectInterface
{
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    void SetMemberRaw(void *, RefObj **, GASValue *, unsigned char *);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf15();
};
struct GASFunctionObject : GASObject
{
};
struct GASCFunctionObject : GASFunctionObject
{
    GASCFunctionObject(int) throw();
    virtual ~GASCFunctionObject() throw();
    int pad[7];
};
struct GASStringContext;
struct GASCapabilitiesCtorFunction : GASCFunctionObject
{
    GASCapabilitiesCtorFunction(GASStringContext *) throw();
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
};
struct GASStringContext
{
    GASGlobalContext *global;
    unsigned char version;
};
__forceinline unsigned **GetStrings(GASStringContext *env)
{
    unsigned address = (unsigned)env->global;
    address += 0x10;
    return (unsigned **)((unsigned *)(unsigned)address + 0x22c / 4);
}
RefObj *__fastcall FUN_00980310(unsigned **, void *, const char *, int, unsigned);
#define INTERN(s)                                                                                                      \
    ((RefObj * (__thiscall *)(unsigned **, const char *, int, unsigned))                                               \
         FUN_00980310)(GetStrings((GASStringContext *)env), s, sizeof(s) - 1, 0)
#define RELEASE(p)                                                                                                     \
    do                                                                                                                 \
    {                                                                                                                  \
        RefObj *rp = (p);                                                                                              \
        --rp->refs;                                                                                                    \
        _ReadWriteBarrier();                                                                                           \
        if (rp->refs == 0)                                                                                             \
            rp->FUN_009802B0();                                                                                        \
    } while (0)
#define SET(name, val)                                                                                                 \
    do                                                                                                                 \
    {                                                                                                                  \
        context = (GASStringContext *)INTERN(name);                                                                    \
        ++((RefObj *)context)->refs;                                                                                   \
        reinterpret_cast<GASObject *>(static_cast<GASObjectInterface *>(this))                                         \
            ->GASObject::SetMemberRaw(env, (RefObj **)&context, &val, &flags);                                         \
        RELEASE(((RefObj *)context));                                                                                  \
    } while (0)
#define SETINITIALIZED(name, kind, init)                                                                               \
    do                                                                                                                 \
    {                                                                                                                  \
        unsigned **manager = GetStrings(env);                                                                          \
        values.val.type = kind;                                                                                        \
        init;                                                                                                          \
        context = (GASStringContext *)((RefObj * (__thiscall *)(unsigned **, const char *, int, unsigned))             \
                                           FUN_00980310)(manager, name, sizeof(name) - 1, 0);                          \
        ++((RefObj *)context)->refs;                                                                                   \
        reinterpret_cast<GASObject *>(static_cast<GASObjectInterface *>(this))                                         \
            ->GASObject::SetMemberRaw(env, (RefObj **)&context, &values.val, &flags);                                  \
        RELEASE(((RefObj *)context));                                                                                  \
    } while (0)
#define CLEAR(v)                                                                                                       \
    do                                                                                                                 \
    {                                                                                                                  \
        if ((v).type >= 5)                                                                                             \
            (v).FUN_00983360();                                                                                        \
    } while (0)
#define RELEASEREG(p)                                                                                                  \
    do                                                                                                                 \
    {                                                                                                                  \
        if (--(p)->refs == 0)                                                                                          \
            (p)->FUN_009802B0();                                                                                       \
    } while (0)
#define SETSTR(key, text)                                                                                              \
    do                                                                                                                 \
    {                                                                                                                  \
        RefObj *str = INTERN(text);                                                                                    \
        ++str->refs;                                                                                                   \
        values.val.type = 5;                                                                                           \
        values.val.data0 = (int)str;                                                                                   \
        ++str->refs;                                                                                                   \
        SET(key, values.val);                                                                                          \
        CLEAR(values.val);                                                                                             \
        RELEASEREG(str);                                                                                               \
    } while (0)
#define SETSTRCOPY(key, text)                                                                                          \
    do                                                                                                                 \
    {                                                                                                                  \
        RefObj *str = INTERN(text);                                                                                    \
        ++str->refs;                                                                                                   \
        _ReadWriteBarrier();                                                                                           \
        ++str->refs;                                                                                                   \
        _ReadWriteBarrier();                                                                                           \
        RELEASEREG(str);                                                                                               \
        values.val.type = 5;                                                                                           \
        values.val.data0 = (int)str;                                                                                   \
        ++str->refs;                                                                                                   \
        SET(key, values.val);                                                                                          \
        CLEAR(values.val);                                                                                             \
        RELEASEREG(str);                                                                                               \
    } while (0)
// Initializes the capabilities object's properties.
// FUNCTION: 0x009C9720
GASCapabilitiesCtorFunction::GASCapabilitiesCtorFunction(GASStringContext *context) throw() : GASCFunctionObject(0)
{
    GASStringContext *env = context;
    unsigned char flags;
    struct
    {
        GASValue boolean;
        GASValue val;
    } values;
    unsigned **manager = GetStrings(env);
    flags = 6;
    values.boolean.type = 2;
    *(bool *)&values.boolean.data0 = false;
    context = (GASStringContext *)((RefObj * (__thiscall *)(unsigned **, const char *, int, unsigned))
                                       FUN_00980310)(manager, "avHardwareDisable", 17, 0);
    ++((RefObj *)context)->refs;
    reinterpret_cast<GASObject *>(static_cast<GASObjectInterface *>(this))
        ->GASObject::SetMemberRaw(env, (RefObj **)&context, &values.boolean, &flags);
    RELEASE(((RefObj *)context));
    SET("hasAccessibility", values.boolean);
    SET("hasAudio", values.boolean);
    SET("hasAudioEncoder", values.boolean);
    SET("hasEmbeddedVideo", values.boolean);
    SET("hasIME", values.boolean);
    SET("hasMP3", values.boolean);
    SET("hasPrinting", values.boolean);
    SET("hasScreenBroadcast", values.boolean);
    SET("hasScreenPlayback", values.boolean);
    SET("hasStreamingAudio", values.boolean);
    SET("hasStreamingVideo", values.boolean);
    SET("hasVideoEncoder", values.boolean);
    SET("isDebugger", values.boolean);
    SET("localFileReadDisable", values.boolean);
    SETSTR("language", "en");
    SETSTRCOPY("manufacturer", "Scaleform Windows");
    SETSTRCOPY("os", "Windows");
    SETINITIALIZED("pixelAspectRatio", 4, values.val.data0 = 1);
    CLEAR(values.val);
    SETSTR("playerType", "External");
    SETSTR("screenColor", "color");
    SETINITIALIZED("screenDPI", 4, values.val.data0 = 72);
    CLEAR(values.val);
    SETSTRCOPY("version", "WIN 8,0,0,0");
    SET("windowlessDisable", values.boolean);
    SETINITIALIZED("screenResolutionX", 10, (void)0);
    CLEAR(values.val);
    SETINITIALIZED("screenResolutionY", 10, (void)0);
    CLEAR(values.val);
    SETINITIALIZED("serverString", 10, (void)0);
    CLEAR(values.val);
    CLEAR(values.boolean);
}
