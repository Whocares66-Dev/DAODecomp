#include <stddef.h>

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    wstring(const wstring& o);
    ~wstring();
};
}

namespace ECBase {
struct ECString;
template<class T> class ECDynArray {
public:
    int pad[4];
    ECDynArray(const ECDynArray& other);
};
}

namespace Multithreading {
class Event;
template<class T> struct SynchSafePointer {
    T* ptr;
    unsigned char weak;
    void CopyFrom(const SynchSafePointer& other);
    SynchSafePointer(const SynchSafePointer& other) { CopyFrom(other); }
    void Release();
    ~SynchSafePointer() { Release(); }
};
class Task {
public:
    __declspec(noinline) Task(int kind) {}
    virtual ~Task() {}
    virtual int RunInline(float timeout);
};
}

void* operator_new(unsigned int size);

namespace GraphicsStructures {
class MorphObject;
class ConstructTask : public Multithreading::Task {
public:
    int unk4[5];
    int field18;
    ConstructTask() : Multithreading::Task(5) { field18 = 0; }
};
class ConstructMorphMergeObjectTask : public ConstructTask {
public:
    Multithreading::Event* field1C;
    ECBase::ECDynArray<ECBase::ECString>* field20;
    Multithreading::SynchSafePointer<MorphObject> field24;
    unsigned char field2C;
    char pad2D[3];
    std::wstring field30;
    int field4C;
    int field50;
    int field54;
    int field58;
    int field5C;
    ConstructMorphMergeObjectTask(Multithreading::Event* event, ECBase::ECDynArray<ECBase::ECString>* partNames, Multithreading::SynchSafePointer<MorphObject> morphHandle, unsigned char flag, const std::wstring& name, int w58, int pool, int w4c, int w50, int w54);
    virtual ~ConstructMorphMergeObjectTask();
};
}

// FUNCTION: 0x005794F0
GraphicsStructures::ConstructMorphMergeObjectTask::ConstructMorphMergeObjectTask(Multithreading::Event* event, ECBase::ECDynArray<ECBase::ECString>* partNames, Multithreading::SynchSafePointer<MorphObject> morphHandle, unsigned char flag, const std::wstring& name, int w58, int pool, int w4c, int w50, int w54)
    : ConstructTask(), field1C(event), field20(0), field24(morphHandle), field2C(flag), field30(name)
{
    field4C = w4c;
    field50 = w50;
    field54 = w54;
    field58 = w58;
    field5C = pool;
    field20 = new ECBase::ECDynArray<ECBase::ECString>(*partNames);
}
