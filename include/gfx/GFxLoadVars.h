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
    GASLoadVarsObject(GASStringContext *scArg = 0) { GUNUSED(scArg); CommonInit(); }
    public:
    GASLoadVarsObject(GASEnvironment* penv);

    virtual ObjectType GetObjectType() const { return Object_LoadVars; }

    virtual bool SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val, const GASPropFlags& flags = GASPropFlags());

    void NotifyOnData(GASEnvironment* penv, GASString& src);
    void NotifyOnHTTPStatus(GASEnvironment* penv, GASNumber httpStatus);
    void NotifyOnLoad(GASEnvironment* penv, bool success);

    void SetLoadedBytes(GASNumber bytesArg)
    {
        if (BytesLoadedTotal < 0) BytesLoadedTotal = 0;
        BytesLoadedCurrent = bytesArg;
        BytesLoadedTotal += bytesArg;
    }

};

class GASLoadVarsProto : public GASPrototype<GASLoadVarsObject>
{
    public:
    GASLoadVarsProto(GASStringContext *psc, GASObject* pprototype, const GASFunctionRef& constructor);

    static void GlobalCtor(const GASFnCall& fn);

    static const GASNameFunction FunctionTable[];

    static void AddRequestHeader(const GASFnCall& fn);
    static void Decode(const GASFnCall& fn);
    static void GetBytesLoaded(const GASFnCall& fn);
    static void GetBytesTotal(const GASFnCall& fn);
    static void Load(const GASFnCall& fn);
    static void Send(const GASFnCall& fn);
    static void SendAndLoad(const GASFnCall& fn);
    static void ToString(const GASFnCall& fn);

    static void DefaultOnData(const GASFnCall& fn);

    static bool LoadVariables(GASEnvironment *penv, GASObjectInterface* pchar, const GFxString& data);
};

#endif
