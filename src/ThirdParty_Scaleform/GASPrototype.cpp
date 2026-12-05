// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxSprite.h"
#include "gfx/GFxObjectProto.h"
#include "gfx/GFxButton.h"
#include "gfx/GFxTextFormat.h"
#include "gfx/GASStyleSheetProto.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxStringObject.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxDate.h"
#include "gfx/GFxTransform.h"
#include "gfx/GFxColorTransform.h"
#include "gfx/GFxText.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxMouse.h"
#include "gfx/GASImeProto.h"
#include "gfx/GFxAsBroadcaster.h"
#include "gfx/GFxBitmapData.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxBoolean.h"
#include "gfx/GFxColor.h"
#include "gfx/GFxLoadVars.h"
#include "gfx/GFxStage.h"
#include "gfx/GFxSelection.h"

// FUNCTION: 0x009200A0 GASPrototype<GASTextFieldObject,GASEnvironment>::SetConstructor

// FUNCTION: 0x00929A10 GASPrototype<GASTextFieldObject,GASEnvironment>::GASPrototype
template GASPrototype<GASTextFieldObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                        const GASFunctionRef &);

// FUNCTION: 0x0096A330 GASPrototype<GASMovieClipObject,GASEnvironment>::InitFunctionMembers
template void GASPrototype<GASMovieClipObject>::InitFunctionMembers(GASStringContext *, const GASNameFunction *,
                                                                    GASObject *);

// FUNCTION: 0x0096A440 GASPrototype<GASMovieClipObject,GASEnvironment>::SetConstructor
template bool GASPrototype<GASMovieClipObject, GASEnvironment>::SetConstructor(GASStringContext *, const GASValue &);

// FUNCTION: 0x0096D020 GASPrototype<GASMovieClipObject,GASEnvironment>::GASPrototype
template GASPrototype<GASMovieClipObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                        const GASFunctionRef &);

// FUNCTION: 0x0096D3C0 GASPrototype<GASMovieClipObject,GASEnvironment>::AddInterface
template void GASPrototype<GASMovieClipObject, GASEnvironment>::AddInterface(GASStringContext *, int,
                                                                             GASFunctionObject *);

// FUNCTION: 0x0096EE10 GASPrototype<GASButtonObject,GASEnvironment>::SetConstructor

// FUNCTION: 0x00971EE0 GASPrototype<GASButtonObject,GASEnvironment>::GASPrototype
template GASPrototype<GASButtonObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                     const GASFunctionRef &);

// FUNCTION: 0x00971FF0 GASPrototype<GASButtonObject,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASButtonObject, GASEnvironment>::GetMemberRaw(GASStringContext *, const GASString &,
                                                                          GASValue *);

// FUNCTION: 0x009826E0 GASPrototype<GASObject,GASEnvironment>::GASPrototype
template GASPrototype<GASObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);

// FUNCTION: 0x0099DB50 GASPrototype<GASObject,GASEnvironment>::GASPrototype
template GASPrototype<GASObject, GASEnvironment>::GASPrototype(GASStringContext *, const GASFunctionRef &);

// FUNCTION: 0x009A3AC0 GASPrototype<GASTextFormatObject,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASTextFormatObject, GASEnvironment>::GetMemberRaw(GASStringContext *, const GASString &,
                                                                              GASValue *);

// FUNCTION: 0x009A3D60 GASPrototype<GASTextFormatObject,GASEnvironment>::AddInterface
template void GASPrototype<GASTextFormatObject, GASEnvironment>::AddInterface(GASStringContext *, int,
                                                                              GASFunctionObject *);

// FUNCTION: 0x009A4B40 GASPrototype<GASAsBroadcaster,GASEnvironment>::GASPrototype
template GASPrototype<GASAsBroadcaster, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                      const GASFunctionRef &);

// FUNCTION: 0x009A53D0 GASPrototype<GASBitmapData,GASEnvironment>::GASPrototype
template GASPrototype<GASBitmapData, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                   const GASFunctionRef &);

// FUNCTION: 0x009A8180 GASPrototype<GASRectangleObject,GASEnvironment>::GASPrototype
template GASPrototype<GASRectangleObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                        const GASFunctionRef &);

// FUNCTION: 0x009AC430 GASPrototype<GASStyleSheetObject,GASEnvironment>::InitFunctionMembers
template void GASPrototype<GASStyleSheetObject>::InitFunctionMembers(GASStringContext *, const GASNameFunction *,
                                                                     GASObject *);

// FUNCTION: 0x009AE370 GASPrototype<GASStyleSheetObject,GASEnvironment>::AddInterface
template void GASPrototype<GASStyleSheetObject, GASEnvironment>::AddInterface(GASStringContext *, int,
                                                                              GASFunctionObject *);

// FUNCTION: 0x009B32E0 GASPrototype<GASNumberObject,GASEnvironment>::GASPrototype
template GASPrototype<GASNumberObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                     const GASFunctionRef &);

// FUNCTION: 0x009B33F0 GASPrototype<GASNumberObject,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASNumberObject, GASEnvironment>::GetMemberRaw(GASStringContext *, const GASString &,
                                                                          GASValue *);

// FUNCTION: 0x009B3680 GASPrototype<GASNumberObject,GASEnvironment>::AddInterface
template void GASPrototype<GASNumberObject, GASEnvironment>::AddInterface(GASStringContext *, int, GASFunctionObject *);

// FUNCTION: 0x009B5780 GASPrototype<GASStringObject,GASEnvironment>::GASPrototype
template GASPrototype<GASStringObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                     const GASFunctionRef &);

// FUNCTION: 0x009B5880 GASPrototype<GASStringObject,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASStringObject, GASEnvironment>::GetMemberRaw(GASStringContext *, const GASString &,
                                                                          GASValue *);

// FUNCTION: 0x009B8980 GASPrototype<GASArrayObject,GASEnvironment>::GASPrototype
template GASPrototype<GASArrayObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                    const GASFunctionRef &);

// FUNCTION: 0x009B8A60 GASPrototype<GASArrayObject,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASArrayObject, GASEnvironment>::GetMemberRaw(GASStringContext *, const GASString &,
                                                                         GASValue *);

// FUNCTION: 0x009B8CF0 GASPrototype<GASArrayObject,GASEnvironment>::AddInterface
template void GASPrototype<GASArrayObject, GASEnvironment>::AddInterface(GASStringContext *, int, GASFunctionObject *);

// FUNCTION: 0x009B9480 GASPrototype<GASBooleanObject,GASEnvironment>::GASPrototype
template GASPrototype<GASBooleanObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                      const GASFunctionRef &);

// FUNCTION: 0x009BA7E0 GASPrototype<GASColorObject,GASEnvironment>::GASPrototype
template GASPrototype<GASColorObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                    const GASFunctionRef &);

// FUNCTION: 0x009BCEE0 GASPrototype<GASLoadVarsObject,GASEnvironment>::GASPrototype
template GASPrototype<GASLoadVarsObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                       const GASFunctionRef &);

// FUNCTION: 0x009BDEF0 GASPrototype<GASStageObject,GASEnvironment>::GASPrototype
template GASPrototype<GASStageObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                    const GASFunctionRef &);

// FUNCTION: 0x009BF190 GASPrototype<GASSelection,GASEnvironment>::GASPrototype
template GASPrototype<GASSelection, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                  const GASFunctionRef &);

// FUNCTION: 0x009C0840 GASPrototype<GASMouse,GASEnvironment>::GASPrototype
template GASPrototype<GASMouse, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);

// FUNCTION: 0x009C3030 GASPrototype<GASDate,GASEnvironment>::GASPrototype
template GASPrototype<GASDate, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);

// FUNCTION: 0x009C3130 GASPrototype<GASDate,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASDate, GASEnvironment>::GetMemberRaw(GASStringContext *, const GASString &, GASValue *);

// FUNCTION: 0x009C32F0 GASPrototype<GASDate,GASEnvironment>::DoesImplement
template bool GASPrototype<GASDate, GASEnvironment>::DoesImplement(GASEnvironment *, const GASObject *) const;

// FUNCTION: 0x009C33C0 GASPrototype<GASDate,GASEnvironment>::AddInterface
template void GASPrototype<GASDate, GASEnvironment>::AddInterface(GASStringContext *, int, GASFunctionObject *);

// FUNCTION: 0x009C4540 GASPrototype<GASTransformObject,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASTransformObject, GASEnvironment>::GetMemberRaw(GASStringContext *, const GASString &,
                                                                             GASValue *);

// FUNCTION: 0x009C7880 GASPrototype<GASObject,GASEnvironment>::DoesImplement
template bool GASPrototype<GASObject, GASEnvironment>::DoesImplement(GASEnvironment *, const GASObject *) const;

// FUNCTION: 0x009C8B70 GASPrototype<GASColorTransformObject,GASEnvironment>::GetMemberRaw
template bool GASPrototype<GASColorTransformObject, GASEnvironment>::GetMemberRaw(GASStringContext *, const GASString &,
                                                                                  GASValue *);

// FUNCTION: 0x009C8D30 GASPrototype<GASColorTransformObject,GASEnvironment>::DoesImplement
template bool GASPrototype<GASColorTransformObject, GASEnvironment>::DoesImplement(GASEnvironment *,
                                                                                   const GASObject *) const;

// FUNCTION: 0x009C8E00 GASPrototype<GASColorTransformObject,GASEnvironment>::AddInterface
template void GASPrototype<GASColorTransformObject, GASEnvironment>::AddInterface(GASStringContext *, int,
                                                                                  GASFunctionObject *);

// FUNCTION: 0x009CAF70 GASPrototype<GASIme,GASEnvironment>::GASPrototype
template GASPrototype<GASIme, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);
