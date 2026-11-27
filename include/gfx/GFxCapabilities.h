#ifndef INC_GFXCAPABILITIES_H
#define INC_GFXCAPABILITIES_H

#include "GFxObject.h"

class GASCapabilitiesCtorFunction : public GASCFunctionObject {
public:
  GASCapabilitiesCtorFunction(GASStringContext *psc);

  virtual bool SetMemberRaw(GASStringContext *scArg, const GASString &nameArg,
                            const GASValue &valArg,
                            const GASPropFlags &flagsArg = GASPropFlags()) {

    GUNUSED4(scArg, nameArg, valArg, flagsArg);
    return false;
  }

  virtual bool GetMember(GASEnvironment *penv, const GASString &name,
                         GASValue *val);
};

#endif
