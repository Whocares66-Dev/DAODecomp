#ifndef INC_GFXCOLOR_H
#define INC_GFXCOLOR_H

#include "GRefCount.h"
#include "GFxCharacter.h"
#include "GFxObject.h"

#include "GFxAction.h"
#include "GFxObjectProto.h"

class GASColorObject;
class GASColorProto;

class GASColorObject : public GASObject
{
    friend class GASColorProto;
    GWeakPtr<GFxASCharacter> pCharacter;

  protected:
    GASColorObject(GASStringContext *scArg = 0)
    {
        GUNUSED(scArg);
    }

  public:
    GASColorObject(GASEnvironment *envArg, GFxASCharacter *characterArg)
    {
        pCharacter = characterArg;
        Set__proto__(envArg->GetSC(), envArg->GetPrototype(GASBuiltin_Color));
    }
    virtual ObjectType GetObjectType() const
    {
        return Object_Color;
    }
};

class GASColorProto : public GASPrototype<GASColorObject>
{
  public:
    GASColorProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor);

    static void GlobalCtor(const GASFnCall &fn);

    static void setTransform(const GASFnCall &fn); // 0x009B9EA0
    static void getTransform(const GASFnCall &fn); // 0x009BA120
    static void setRGB(const GASFnCall &fn);       // 0x009BA400
    static void getRGB(const GASFnCall &fn);       // 0x009BA550
};

#endif
