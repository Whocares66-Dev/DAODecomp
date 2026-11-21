#include "../../include/GUI/GUIPaperdoll/CommandCreateMorph.h"

namespace ECMemory { void operator_delete(void* p); }

// FUNCTION: 0x007B16F0
void GUI::GUIPaperdoll::CommandCreateMorph::Finish()
{
    if (busy != 0) {
        owner->doneEvent.Wait(0xffffffff);
        Execute();
        busy = 0;
    }
}

// FUNCTION: 0x007B2A30
GUI::GUIPaperdoll::CommandCreateMorph::~CommandCreateMorph()
{
    if (owner != 0 && worker != 0) {
        if (worker->state != 3) {
            owner->doneEvent.Wait(0xffffffff);
        }
        if (owner != 0) {
            delete owner;
        }
        CreateMorphWorker* w = worker;
        if (w != 0) {
            w->mutex.~Mutex();
            ECMemory::operator_delete(w);
        }
    }
}

// FUNCTION: 0x007C11D0
void GUI::GUIPaperdoll::CommandCreateMorph::Execute()
{
    void* v58 = paperdoll->unk58;
    if (unk14 == v58 && unk8 == paperdoll->unk2f0) {
        if (busy != 0) {
            if (worker->state == 3) {
                GUIPaperdoll::s_pendingHeadMorph = (int*)&owner->handle7c;
                owner->handle7c.Assign(0);
                busy = 0;
            }
            return;
        }
        GUIPaperdoll::s_pendingHeadMorph.Assign(0);
        if (paperdoll->morphSub2f8 != 0) {
            paperdoll->morphSub2f8->sub.slot51();
        }
        worker = new ECResMan::ReadRequest(0);
        owner = (CreateMorphOwner*)new GUI::ComposeMorphTask(&paperdoll->morphSub2f8, &paperdoll->morphSub2fc);
        paperdoll->unkD8 = 1;
        paperdoll->BuildMorphRecipe((char*)owner + 0x1c);
        paperdoll->unkD8 = 0;
        owner->doneEvent.Reset();
        Multithreading::ThreadManager::Get()->QueueTask((Multithreading::Task*)owner, (Multithreading::Task*)worker);
        busy = 1;
        return;
    }
    else {
        if (busy != 0) {
            if (worker->state == 3) {
                busy = 0;
            }
            if (busy != 0) return;
        }
        GUIPaperdoll::s_pendingHeadMorph.Assign(0);
    }
}

