#include <stddef.h>

namespace std {
template<class T> struct vector {
    ~vector();
};
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Multithreading {
struct SynchSafePointer {
    void* ptr;
    void Release();
    ~SynchSafePointer() { Release(); }
};
class Task {
public:
    virtual ~Task() {}
    virtual int RunInline(float timeout);
    virtual int Execute(float timeout);
};
class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
};
class Event {
public:
    bool Set();
};
class SynchSafeDeleteQueue {
public:
    char pad0[0x10];
    Mutex mutex;
    static SynchSafeDeleteQueue* Get();
};
}

namespace ECMemory {
void __cdecl PushPoolId(unsigned int id);
void __cdecl PopPoolId(unsigned int id) throw();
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

class GraphicsStructuresManager {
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
    virtual MorphObject* Slot12(void* a, void* b, int c, unsigned int d, int e, int f, int g);
    static GraphicsStructuresManager* Get();
};

class ConstructTask : public Multithreading::Task {
public:
};
class ConstructMorphMergeObjectTask : public ConstructTask {
public:
    int unk4[5];
    MorphObject* field18;
    Multithreading::Event* field1C;
    std::vector<std::wstring>* field20;
    Multithreading::SynchSafePointer field24;
    int unk28;
    unsigned char field2C;
    unsigned char pad2D[3];
    std::wstring field30;
    int field4C;
    int field50;
    int field54;
    int field58;
    unsigned int field5C;
    virtual ~ConstructMorphMergeObjectTask();
    virtual int Execute(float timeout);
};
}

class PoolScope {
public:
    unsigned int id;
    PoolScope(unsigned int i) : id(i) { ECMemory::PushPoolId(id); }
    ~PoolScope() throw() { ECMemory::PopPoolId(id); }
};

// FUNCTION: 0x00572DC0
int GraphicsStructures::ConstructMorphMergeObjectTask::Execute(float timeout)
{
    PoolScope scope(field5C);
    Multithreading::SynchSafeDeleteQueue* q = Multithreading::SynchSafeDeleteQueue::Get();
    q->mutex.Lock(-1);
    GraphicsStructuresManager* mgr = GraphicsStructuresManager::Get();
    field18 = mgr->Slot12(field20, &field30, field58, field5C, field4C, field50, field54);
    field18->Slot49(&field24, field2C);
    q = Multithreading::SynchSafeDeleteQueue::Get();
    q->mutex.Unlock();
    if (field1C != 0) {
        field1C->Set();
    }
    return 3;
}
