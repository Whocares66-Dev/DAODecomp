#include "CAmbientDialogManager.h"
#include "AmbientDialogEntry.h"
#include "CClientExoApp.h"
#include "CCObject.h"
#include "AnimBase.h"
#include "FloatyLayer.h"
#include "Conversation.h"
#include "GameMode.h"
#include "GameModeController.h"
#include "SavedBark.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

template <> inline __declspec(noinline) bool SmartData::Attribute<bool>::Get() throw()
{
    return this->value;
}
template <> void std::list<std::pair<const unsigned int, AmbientDialogEntry *> >::_Tidy() throw();

static __forceinline bool CanUpdateMode(GameModeController *ctrl)
{
    return ctrl->currentModeObject->RunsAmbientDialog();
}

static __forceinline bool UpdateGate(CAmbientDialogManager *self, CClientExoApp *app)
{
    if (!app->pausedFlag.Get() && CanUpdateMode(g_clientExoApp->gameModeController))
    {
        self->gateWasShut = false;
        return true;
    }
    if (!self->gateWasShut)
        self->ResetEntryTimers();
    self->gateWasShut = true;
    return false;
}

static __forceinline unsigned int BarkCount(ECBase::ECDynArray<SavedBark *> &a)
{
    return a.RawFirst() ? static_cast<unsigned int>(a.RawLast() - a.RawFirst()) : 0;
}

static __forceinline unsigned int BarkSize(ECBase::ECDynArray<SavedBark *> &a)
{
    SavedBark **f = a.RawFirst();
    if (f == 0)
        return 0;
    SavedBark **l = *const_cast<SavedBark **volatile *>(&a.RawLastRef());
    return (unsigned int)(l - f);
}

static __forceinline SavedBark *&BarkAt(ECBase::ECDynArray<SavedBark *> &a, unsigned int n)
{
    unsigned int sz = BarkSize(a);
    if (sz != 0)
    {
        if (!(n < sz))
            _invalid_parameter_noinfo();
        return a.RawFirst()[n];
    }
    return ECBase::ECDynArray<SavedBark *>::s_default;
}

typedef ECBase::ECHashMap<unsigned int, AmbientDialogEntry *> EntryMap;

static __forceinline void CopyEntries(EntryMap &dst, const EntryMap &src)
{
    static_cast<EntryMap::Base &>(dst) = src;
}

template <> EntryMap::Iterator EntryMap::Base::_Mybase::lower_bound(const unsigned int &);

// FUNCTION: 0x006FF570
void CAmbientDialogManager::Update(float dt)
{
    CClientExoApp *app = g_clientExoApp;
    if (!UpdateGate(this, app))
        return;
    {
        EntryMap copy;
        CopyEntries(copy, Get()->entries);
        EntryMap::Cursor it = copy.First();
        if (it.second)
        {
            do
            {
                const unsigned &key = copy.GetKey(it);
                EntryMap &cur = Get()->entries;
                bool has = false;
                if (!cur.empty())
                {
                    EntryMap::Iterator last = cur.end();
                    EntryMap::Iterator found = cur.lower_bound(key);
                    if (found != last)
                        has = true;
                }
                if (has)
                {
                    AmbientDialogEntry *entry = copy.GetValue(it);
                    if (entry)
                    {
                        if (entry->armed)
                        {
                            if (entry->IsReady() && !PlayLine(entry))
                                EndEntry(entry->owner, false);
                        }
                        else
                        {
                            entry->timer -= dt;
                            CGameObject *gameObject = g_clientExoApp->GetGameObjectById(entry->speaker);
                            CCObject *object;
                            if (!gameObject)
                                object = 0;
                            else
                                object = reinterpret_cast<CCObject *>(gameObject->vf18());
                            if (entry->timer <= 0.0f)
                            {
                                if (object)
                                {
                                    AnimBase *anim = object->GetAnimation();
                                    if (anim->HasVoice() && !anim->IsVoiceFinished())
                                        goto nextEntry;
                                }
                                FloatyLayer::Get()->RemoveFloaty(entry->floatyId);
                                entry->floatyId = -1;
                                if (entry->revertAnim && gameObject)
                                    object->Play(1, 1.0f, -2.0f, 1);
                                if (!entry->conversation->Advance(-1))
                                    EndEntry(entry->owner, false);
                            }
                        }
                    }
                }
            nextEntry:
                _ReadWriteBarrier();
                copy.Next(it);
            } while (it.second);
        }
        ECBase::ECDynArray<SavedBark *> &barks = *reinterpret_cast<ECBase::ECDynArray<SavedBark *> *>(savedBarks);
        while (BarkCount(barks) != 0)
        {
            Conversation *c = 0;
            SavedBark *bark = BarkAt(barks, 0);
            if (bark)
            {
                c = new Conversation;
                if (c && c->Open(reinterpret_cast<unsigned int>(bark->owner), bark->unk4, &bark->text))
                {
                    c->startStrref = bark->unk24;
                    c->Start();
                    c->PlayStartLine();
                }
                delete bark;
            }
            barks.SwapRemoveAt(0);
        }
    }
}
