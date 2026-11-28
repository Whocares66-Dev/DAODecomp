#include "GUI/GUIPaperdoll.h"
#include "GUI/ComposeMorphTask.h"
#include "ECResMan/ReadRequest.h"
#include "GraphicsStructures/Object.h"
#include "Multithreading/ThreadManager.h"

// FUNCTION: 0x007B16F0
void GUI::GUIPaperdoll::CommandCreateMorph::Finish()
{
    if (busy != 0)
    {
        owner->done.Wait(0xffffffff);
        Execute();
        busy = 0;
    }
}

// FUNCTION: 0x007B2A30
GUI::GUIPaperdoll::CommandCreateMorph::~CommandCreateMorph()
{
    if (owner != 0 && worker != 0)
    {
        if (worker->unk4 != 3)
        {
            owner->done.Wait(0xffffffff);
        }
        if (owner != 0)
        {
            delete owner;
        }
        ECResMan::ReadRequest *w = worker;
        if (w != 0)
        {
            w->mutex.~Mutex();
            ::operator delete(w);
        }
    }
}

// FUNCTION: 0x007C11D0
void GUI::GUIPaperdoll::CommandCreateMorph::Execute()
{
    void *v58 = paperdoll->sourceCreature;
    if (source == v58 && request == paperdoll->creatureRequestId)
    {
        if (busy != 0)
        {
            if (worker->unk4 == 3)
            {
                GUIPaperdoll::s_pendingHeadMorph = owner->morph;
                owner->morph = 0;
                busy = 0;
            }
            return;
        }
        GUIPaperdoll::s_pendingHeadMorph = 0;
        if (paperdoll->morphSub2f8 != 0)
        {
            paperdoll->morphSub2f8->ClearMorph();
        }
        worker = new ECResMan::ReadRequest(0);
        owner = new GUI::ComposeMorphTask(&paperdoll->morphSub2f8, &paperdoll->morphSub2fc);
        paperdoll->flagD8 = 1;
        paperdoll->BuildMorphRecipe(&owner->headPreset);
        paperdoll->flagD8 = 0;
        owner->done.Reset();
        Multithreading::ThreadManager::Get()->QueueTask(owner, (Multithreading::Task *)worker);
        busy = 1;
        return;
    }
    else
    {
        if (busy != 0)
        {
            if (worker->unk4 == 3)
            {
                busy = 0;
            }
            if (busy != 0)
                return;
        }
        GUIPaperdoll::s_pendingHeadMorph = 0;
    }
}
