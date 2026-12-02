// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxSoundObject.h"

void EmptyNativeConstructor(const GASFnCall &fn);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

template <> GASPrototype<GASSoundObject>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);
template <>
void GASPrototype<GASSoundObject>::InitFunctionMembers(GASStringContext *, const GASNameFunction *, GASObject *);
extern const GASNameFunction DAT_00B51E20[];

// FUNCTION: 0x009B99D0
void GASSoundProto::GetBytesLoaded(const GASFnCall &fn)
{
    GASValue *result = fn.Result;
    if (result->T.Type >= GASValue::STRING)
        result->DropRefs();
    result->NV.Int32Value = 0;
    _ReadWriteBarrier();
    result->T.Type = GASValue::INTEGER;
}

// FUNCTION: 0x009B9CA0
GASSoundProto::GASSoundProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASSoundObject>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, DAT_00B51E20, prototype);
}

// FUNCTION: 0x009BE240
void GASSoundProto::GetTransform(const GASFnCall &fn)
{
    GASValue *result = fn.Result;
    result->DropRefs();
    result->T.Type = GASValue::UNDEFINED;
}

const GASNameFunction DAT_00B51E20[] = {{"attachSound", &EmptyNativeConstructor},
                                        {"getBytesLoaded", &GASSoundProto::GetBytesLoaded},
                                        {"getBytesTotal", &GASSoundProto::GetBytesLoaded},
                                        {"getPan", &GASSoundProto::GetBytesLoaded},
                                        {"getTransform", &GASSoundProto::GetTransform},
                                        {"getVolume", &GASSoundProto::GetBytesLoaded},
                                        {"loadSound", &EmptyNativeConstructor},
                                        {"setPan", &EmptyNativeConstructor},
                                        {"setTransform", &EmptyNativeConstructor},
                                        {"setVolume", &EmptyNativeConstructor},
                                        {"start", &EmptyNativeConstructor},
                                        {"stop", &EmptyNativeConstructor},
                                        {0, 0}};
