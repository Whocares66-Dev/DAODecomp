// Candidate for 0x007C11D0 GUI::GUIPaperdoll::CommandCreateMorph::Execute.

#pragma once
#include "Multithreading/ThreadManager.h"
#include "Multithreading/Event.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/Task.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECResMan/ReadRequest.h"
#include "GUI/ComposeMorphTask.h"

namespace GraphicsStructures { class Object; class Morph; }

namespace GUI {
class GUIPaperdoll {
public:
    class Command {
    public:
        virtual ~Command() {}
        virtual void Execute() = 0;
        virtual void Finish();
    };

    class CommandCreateMorph : public Command {
    public:
        virtual ~CommandCreateMorph();
        virtual void Execute();
        virtual void Finish();
        unsigned char busy;      // +0x4
        char pad5[3];
        int unk8;                // +0x8
        ComposeMorphTask* owner; // +0xc
        ECResMan::ReadRequest* worker; // +0x10
        void* unk14;             // +0x14
        GUIPaperdoll* paperdoll; // +0x18
    };

    char pad0[0x58];
    void* unk58;
    char pad1[0xd8 - 0x5c];
    unsigned char unkD8; // +0xd8
    char pad2[0x2f0 - 0xd9];
    int unk2f0;
    char pad3[0x2f8 - 0x2f4];
    GraphicsStructures::Object* morphSub2f8;   // +0x2f8: Execute calls its slot 51 ClearMorph (IBaseObject at +8, vftable +0xCC)
    ECBase::ECDynArray<ECBase::ECString> morphSub2fc;   // +0x2fc: ComposeMorphTask's stored part names

    void BuildMorphRecipe(HeadPreset* recipe);
    static Multithreading::SynchSafePointer<GraphicsStructures::Morph> s_pendingHeadMorph;
};
}

