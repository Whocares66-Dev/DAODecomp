#pragma once

#include <stddef.h>

namespace std {
template<class T> struct vector {
    ~vector();
};
}

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
wstring(const wstring& o);
};
}

namespace Multithreading {
class Event {
public:
    bool Set();
};
}

namespace GraphicsStructures {
class MorphObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49(void* p, unsigned char flag);
};
}

namespace ECBase {
struct ECString;
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad[4];
    ECDynArray(const ECDynArray& other);
};
}

namespace Multithreading {
class Event;
}

namespace Multithreading {
template<class T> struct SynchSafePointer {
    T* ptr;
    unsigned char weak;
    void CopyFrom(const SynchSafePointer& other);
    SynchSafePointer(const SynchSafePointer& other) { CopyFrom(other); }
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace GraphicsStructures {
class MorphObject;
}

namespace Multithreading { class Task { public: __declspec(noinline) Task(int kind) {} virtual ~Task() {} virtual int RunInline(float timeout); virtual int Execute(float timeout); virtual Task* RemoveFromQueue(class QueueOwner* owner); virtual int GetStageCount(); }; }
namespace GraphicsStructures {
class ConstructTask : public Multithreading::Task {
public:
    int unk4[5];
    MorphObject* field18;
    ConstructTask() : Multithreading::Task(5) { field18 = 0; }
};
}

namespace GraphicsStructures {
class ConstructMorphMergeObjectTask : public GraphicsStructures::ConstructTask {
public:
    virtual ~ConstructMorphMergeObjectTask();  // slot 0, 0x00579680
    virtual int Execute(float timeout);  // override slot 2, matched, 0x00572DC0
    ConstructMorphMergeObjectTask(Multithreading::Event* event, ECBase::ECDynArray<ECBase::ECString>* partNames, Multithreading::SynchSafePointer<MorphObject> morphHandle, unsigned char flag, const std::wstring& name, int w58, int pool, int w4c, int w50, int w54);
    Multithreading::Event* field1C;
    ECBase::ECDynArray<ECBase::ECString>* field20;
    Multithreading::SynchSafePointer<MorphObject> field24;
    unsigned char field2C;  // +0x2C own, 2 files; overlapped by weaker: int[2] unk28 +0x28
    char pad_002D[0x3];  // +0x2D unproven
    std::wstring field30;  // +0x30 own, 3 files
    int field4C;  // +0x4C own, 2 files
    int field50;  // +0x50 own, 2 files
    int field54;  // +0x54 own, 2 files
    int field58;  // +0x58 own, 2 files
    unsigned int field5C;  // +0x5C own, 1 files; also: int field5C (own, 1 files)
};
}



