#ifndef INC_GFXLOADVARS_H
#define INC_GFXLOADVARS_H

#include "GFxObject.h"
#include "GFxObjectProto.h"

class GASLoadVarsObject;
class GASLoadVarsProto;

class GASLoadVarsObject : public GASObject
{
    friend class GASLoadVarsProto;
    GASNumber BytesLoadedCurrent;
    GASNumber BytesLoadedTotal;

    void CommonInit()
    {
        BytesLoadedCurrent = -1;
        BytesLoadedTotal = -1;
    };

  protected:
    GASLoadVarsObject(GASStringContext *scArg = 0)
    {
        GUNUSED(scArg);
        CommonInit();
    }
    GASLoadVarsObject(GASStringContext *psc, GASObject *pprototype)
    {
        Set__proto__(psc, pprototype);
        CommonInit();
    }

  public:
    GASLoadVarsObject(GASEnvironment *penv);

    virtual ObjectType GetObjectType() const
    {
        return Object_LoadVars;
    }

    virtual bool SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                           const GASPropFlags &flags = GASPropFlags());

    void NotifyOnData(GASEnvironment *penv, GASString &src);
    void NotifyOnHTTPStatus(GASEnvironment *penv, GASNumber httpStatus);
    void NotifyOnLoad(GASEnvironment *penv, bool success);

    void SetLoadedBytes(GASNumber bytesArg)
    {
        if (BytesLoadedTotal < 0)
            BytesLoadedTotal = 0;
        BytesLoadedCurrent = bytesArg;
        BytesLoadedTotal += bytesArg;
    }
};

class GASLoadVarsProto : public GASPrototype<GASLoadVarsObject>
{
  public:
    GASLoadVarsProto(GASStringContext *psc, GASObject *pprototype,
                     const GASFunctionRef &constructor); // 0x009BD0D0

    virtual bool IsBuiltinPrototype() const
    {
        return true;
    } // 0x004137C0

    static void GlobalCtor(const GASFnCall &fn);

    static const GASNameFunction FunctionTable[];

    static void addRequestHeader(const GASFnCall &fn); // 0x009BC8E0
    static void decode(const GASFnCall &fn);           // 0x009BC920
    static void getBytesLoaded(const GASFnCall &fn);   // 0x009BC250
    static void getBytesTotal(const GASFnCall &fn);    // 0x009BC2D0
    static void load(const GASFnCall &fn);             // 0x009BC350
    static void send(const GASFnCall &fn);             // 0x009BCA00
    static void sendAndLoad(const GASFnCall &fn);      // 0x009BCA40
    static void ToString(const GASFnCall &fn);

    static void DefaultOnData(const GASFnCall &fn);

    static bool LoadVariables(GASEnvironment *penv, GASObjectInterface *pchar, const GFxString &data);
};

#endif
