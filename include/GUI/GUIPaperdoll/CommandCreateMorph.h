// Candidate for 0x007C11D0 GUI::GUIPaperdoll::CommandCreateMorph::Execute.

#pragma once
#include "Multithreading/Mutex.h"

namespace Multithreading {
class Event {
public:
    bool Reset();
    void Wait(unsigned int timeoutMs);
};
class Task {
public:
    virtual ~Task();
};
class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(Task* waiter, Task* task);
};
}

namespace General {
class SafePointer {
public:
    void Assign(void* target);
    int pad0;
    int pad1;
};
}

class ResourceHandle : public General::SafePointer {
public:
    void operator=(int* other);
};

namespace ECResMan {
class ReadRequest {
public:
    ReadRequest(void* resource);
    int pad0;
    int state;   // +0x4
    Multithreading::Mutex mutex;
};
}



namespace GUI {
class ComposeMorphTask {
public:
    ComposeMorphTask(void* headPartsSlot, void* partNamesSlot);
    char pad0[0x90];
};

class GUIPaperdoll {
public:
    class Command {
    public:
        virtual ~Command() {}
        virtual void Execute() = 0;
        virtual void Finish();
    };

    struct CreateMorphOwner {
        virtual ~CreateMorphOwner();
        char pad0[0x78];
        General::SafePointer handle7c;   // +0x7c
        char pad1[0x8c - 0x84];
        Multithreading::Event doneEvent; // +0x8c
    };

    typedef ECResMan::ReadRequest CreateMorphWorker;

    class CommandCreateMorph : public Command {
    public:
        virtual ~CommandCreateMorph();
        virtual void Execute();
        virtual void Finish();
        unsigned char busy;      // +0x4
        char pad5[3];
        int unk8;                // +0x8
        CreateMorphOwner* owner; // +0xc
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
    struct {
        char pad0[8];
        struct {
            virtual void slot0();
            virtual void slot1();
            virtual void slot2();
            virtual void slot3();
            virtual void slot4();
            virtual void slot5();
            virtual void slot6();
            virtual void slot7();
            virtual void slot8();
            virtual void slot9();
            virtual void slot10();
            virtual void slot11();
            virtual void slot12();
            virtual void slot13();
            virtual void slot14();
            virtual void slot15();
            virtual void slot16();
            virtual void slot17();
            virtual void slot18();
            virtual void slot19();
            virtual void slot20();
            virtual void slot21();
            virtual void slot22();
            virtual void slot23();
            virtual void slot24();
            virtual void slot25();
            virtual void slot26();
            virtual void slot27();
            virtual void slot28();
            virtual void slot29();
            virtual void slot30();
            virtual void slot31();
            virtual void slot32();
            virtual void slot33();
            virtual void slot34();
            virtual void slot35();
            virtual void slot36();
            virtual void slot37();
            virtual void slot38();
            virtual void slot39();
            virtual void slot40();
            virtual void slot41();
            virtual void slot42();
            virtual void slot43();
            virtual void slot44();
            virtual void slot45();
            virtual void slot46();
            virtual void slot47();
            virtual void slot48();
            virtual void slot49();
            virtual void slot50();
            virtual void slot51();
        } sub;
    } *morphSub2f8;   // +0x2f8
    void* morphSub2fc;   // +0x2fc

    void BuildMorphRecipe(void* recipe);
    static ResourceHandle s_pendingHeadMorph;
};
}

