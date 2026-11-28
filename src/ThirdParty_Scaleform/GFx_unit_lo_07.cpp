// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS

#include "gfx/GTLTypes.h"
#include "gfx/GFxASString.h"
#include "gfx/GRefCount.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxIMEManager.h"
#include "GFxFontManagerStates.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxFunction.h"
#include "gfx/GFxObjectProto.h"
#include "gfx/GFxArray.h"

struct Val8
{
    int unk0;
    GPtr<GRefCountBaseImpl> unk4;
};

typedef GASStringHash<Val8> MyHash;

// From src/ThirdParty_Scaleform/0x009272E0_FUN_009272E0.cpp
// FUNCTION: 0x009272E0 std::ghash_set<std::ghash_node<GASString,Val8,GASStringHashFunctor>,std::ghash_node<GASString,Val8,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,Val8,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,Val8,GASStringHashFunctor>,std::ghash_node<GASString,Val8,GASStringHashFunctor>::node_hashf> >::add<std::ghash_node<GASString,Val8,GASStringHashFunctor> >
void Emit_009272E0(MyHash *h, const GASString &k, const Val8 &v)
{
    h->add(k, v);
    h->set_capacity(16);
}

struct GASLazyClassEntry
{
    void *pFactory;
    GPtr<GASObject> pObject;
};

// Looks up a lazy class entry in GASGlobalContext (+0x278) by GASString (passed
// by value).
// From src/ThirdParty_Scaleform/0x00939010_FUN_00939010.cpp
// FUNCTION: 0x00939010
GASLazyClassEntry *__fastcall FUN_00939010(GASGlobalContext *self, void *, GASString name)
{
    GASStringHash<GASLazyClassEntry> *table =
        reinterpret_cast<GASStringHash<GASLazyClassEntry> *>((char *)self + 0x278);
    GASLazyClassEntry *entry = table->get_CaseCheck(name, true);
    if (entry)
        return entry;
    return 0;
}

struct GFxMovieRootUnk9EC : public GNewOverrideBase
{
    void FUN_00955BD0();
    ~GFxMovieRootUnk9EC()
    {
        FUN_00955BD0();
    }
};

// From src/ThirdParty_Scaleform/0x0095B470_FUN_0095B470.cpp
// FUNCTION: 0x0095B470
GFxMovieRoot::~GFxMovieRoot()
{
    GPtr<GFxIMEManager> pimeManager = GetIMEManager();
    if (pimeManager && pimeManager->IsMovieActive(this))
        pimeManager->ClearActiveMovie();

    delete pIMECandidateListStyle;

    pFontManagerStates = 0;

    if (pLevel0Movie)
    {
        pGlobalContext->GetStringManager()->SetLeakReportLog(pLevel0Movie->GetLog(), pLevel0Def->GetFileURL());
    }

    ShutdownTimers();

    for (UPInt i = MovieLevels.size(); i > 0; --i)
        MovieLevels[i - 1].pSprite->ClearDisplayList();

    for (UPInt i = MovieLevels.size(); i > 0; --i)
        MovieLevels[i - 1].pSprite->ForceShutdown();

    MovieLevels.clear();

    ClearStickyVariables();

    delete pRetValHolder;

    while (pLoadQueueHead)
    {
        GFxLoadQueueEntry *pentry = pLoadQueueHead;
        pLoadQueueHead = pentry->pNext;
        delete pentry;
    }

    while (pLoadQueueMTHead)
    {
        GFxLoadQueueEntryMT *pentry = pLoadQueueMTHead;
        pLoadQueueMTHead = pentry->pNext;
        delete pentry;
    }

    *(GFxMovieRoot **)((UByte *)pGlobalContext.GetPtr() + 0x27C) = 0;

    delete (GFxMovieRootUnk9EC *)unk9EC;
}

typedef GTL::ghash_node<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor> GFxEventHandlerNode;
typedef GTL::ghash<GFxEventId, GTL::garray<GASValue>, GFxEventIdHashFunctor>::container GFxEventHandlerSet;

// The exe calls check_expand out of line here (0x0097F560).
template <> inline __declspec(noinline) void GFxEventHandlerSet::check_expand()
{
    if (pTable == NULL)
    {
        set_raw_capacity(GFC_HASH_MIN_SIZE);
    }
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
    {
        set_raw_capacity((pTable->SizeMask + 1) * 2);
    }
}

// Adds a copy of an event-handler node to the set behind
// GFxASCharacter::EventHandlers (used when the hash is copied).
// From src/ThirdParty_Scaleform/0x0097F170_FUN_0097F170.cpp
// FUNCTION: 0x0097F170 std::ghash_set::add
template void GFxEventHandlerSet::add<GFxEventHandlerNode>(const GFxEventHandlerNode &, size_t);

__forceinline GASFnCall::~GASFnCall()
{
}

// From src/ThirdParty_Scaleform/0x00981530_FUN_00981530.cpp
// FUNCTION: 0x00981530
void GASFunctionProto::Apply(const GASFnCall &fn)
{
    GPtr<GASObject> objHolder;
    GPtr<GFxASCharacter> charHolder;
    GASObjectInterface *pthis = 0;
    int nargs = 0;

    fn.Result->SetUndefined();

    GPtr<GASArrayObject> pargs;
    if (fn.NArgs >= 1)
    {
        pthis = fn.Arg(0).ToObjectInterface(fn.Env);
        if (pthis)
        {
            if (pthis->IsASCharacter())
                charHolder = pthis->ToASCharacter();
            else
                objHolder = static_cast<GASObject *>(pthis);
        }
    }
    if (fn.NArgs >= 2)
    {
        GASObject *pobj = fn.Arg(1).ToObject(fn.Env);
        if (pobj && pobj->GetObjectType() == GASObjectInterface::Object_Array)
        {
            pargs = (GASArrayObject *)pobj;
            nargs = pargs->GetSize();
            if (nargs > 0)
            {
                for (int i = nargs - 1; i >= 0; --i)
                {
                    fn.Env->Push(*pargs->GetElementPtr(i));
                }
            }
        }
    }

    GASValue result;
    if (!fn.ThisFunctionRef.IsNull())
    {
        fn.ThisFunctionRef.Invoke(GASFnCall(&result, pthis, fn.Env, nargs, fn.Env->GetTopIndex()));
    }
    else
    {
        GPtr<GASFunctionObject> func = static_cast<GASFunctionObject *>(fn.ThisPtr);
        func->Invoke(GASFnCall(&result, pthis, fn.Env, nargs, fn.Env->GetTopIndex()), 0);
    }
    if (nargs > 0)
        fn.Env->Drop(nargs);

    *fn.Result = result;
}
