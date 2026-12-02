// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAsBroadcaster.h"

template <> GASPrototype<GASAsBroadcaster>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);
template <>
void GASPrototype<GASAsBroadcaster>::InitFunctionMembers(GASStringContext *, const GASNameFunction *, GASObject *);
extern const GASNameFunction DAT_00B4FF54[];

// FUNCTION: 0x009A4720
void GASAsBroadcasterProto::AddListener(const GASFnCall &fn)
{
    if (fn.NArgs >= 1)
    {
        GASAsBroadcaster::AddListener(fn.Env, fn.ThisPtr, fn.Arg(0).ToObjectInterface(fn.Env));
        fn.Result->SetBool(true);
    }
}

// FUNCTION: 0x009A4770
void GASAsBroadcasterProto::BroadcastMessage(const GASFnCall &fn)
{
    if (fn.NArgs >= 1)
    {
        const GASString eventName = fn.Arg(0).ToString(fn.Env);
        GASAsBroadcaster::BroadcastMessage(fn.Env, fn.ThisPtr, eventName, fn.NArgs - 1, fn.Env->GetTopIndex() - 4);
        fn.Result->SetUndefined();
    }
}

// FUNCTION: 0x009A47F0
void GASAsBroadcasterProto::RemoveListener(const GASFnCall &fn)
{
    if (fn.NArgs >= 1)
        fn.Result->SetBool(GASAsBroadcaster::RemoveListener(fn.Env, fn.ThisPtr, fn.Arg(0).ToObjectInterface(fn.Env)));
}

// FUNCTION: 0x009A4D00
GASAsBroadcasterProto::GASAsBroadcasterProto(GASStringContext *sc, GASObject *prototype,
                                             const GASFunctionRef &constructor)
    : GASPrototype<GASAsBroadcaster>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, DAT_00B4FF54, prototype);
}

const GASNameFunction DAT_00B4FF54[] = {{"addListener", &GASAsBroadcasterProto::AddListener},
                                        {"broadcastMessage", &GASAsBroadcasterProto::BroadcastMessage},
                                        {"removeListener", &GASAsBroadcasterProto::RemoveListener},
                                        {0, 0}};
