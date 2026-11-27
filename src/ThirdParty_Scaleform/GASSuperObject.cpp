// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxObjectProto.h"

// FUNCTION: 0x00939C30
GASSuperObject::GASSuperObject(GASObject *superProtoArg,
                               GASObjectInterface *_thisArg,
                               const GASFunctionRef &ctorArg)
    : SuperProto(superProtoArg), RealThis(_thisArg), Constructor(ctorArg) {
  pProto = superProtoArg;
}

// FUNCTION: 0x00939CB0 GASSuperObject::Get__constructor__

// FUNCTION: 0x00939CE0 GASSuperObject::SetMember

// FUNCTION: 0x00939CF0 GASSuperObject::SetMemberRaw

// FUNCTION: 0x00939D00 GASSuperObject::GetMember

// FUNCTION: 0x00939D10 GASSuperObject::GetMemberRaw

// FUNCTION: 0x00939D20 GASSuperObject::FindMember

// FUNCTION: 0x00939D30 GASSuperObject::DeleteMember

// FUNCTION: 0x00939D40 GASSuperObject::SetMemberFlags

// FUNCTION: 0x00939D50 GASSuperObject::VisitMembers

// FUNCTION: 0x00939D60 GASSuperObject::HasMember

// FUNCTION: 0x00939D70 GASSuperObject::~GASSuperObject

// From src/ThirdParty_Scaleform/0x00981020_FUN_00981020.cpp
// FUNCTION: 0x00981020
void GASSuperObject::ResetAltProto() {
  if (SavedProto) {
    SuperProto = SavedProto;
    SavedProto = NULL;
    pProto = SuperProto;
  }
}
