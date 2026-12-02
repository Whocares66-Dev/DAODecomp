#ifndef INC_GFXCAPABILITIES_H
#define INC_GFXCAPABILITIES_H

#include "GFxObject.h"

class GASCapabilitiesCtorFunction : public GASCFunctionObject
{
  public:
    GASCapabilitiesCtorFunction(GASStringContext *psc); // 0x009C9720

    static GASFunctionRef Register(GASGlobalContext *pgc); // 0x009CA9B0

    virtual bool SetMemberRaw(GASStringContext *scArg, const GASString &nameArg, const GASValue &valArg,
                              const GASPropFlags &flagsArg = GASPropFlags())
    {

        GUNUSED4(scArg, nameArg, valArg, flagsArg);
        return false;
    }

    virtual bool GetMember(GASEnvironment *penv, const GASString &name, GASValue *val);
};

#endif
