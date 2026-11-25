#pragma once
#include <windows.h>
namespace Multithreading {
class Event {
public:
    void* handle;  // the whole object: constructor 0x004E60D0 stores only the CreateEventW result
    Event(unsigned char manualReset, unsigned char initialState);
    ~Event();
    bool Set();
};
class SynchSafePointer {
public:
    int pad0[2];
    SynchSafePointer(void* object);
    void Release();
    ~SynchSafePointer() { Release(); }
};
class Task {
public:
    Task(int kind);
    virtual ~Task() {}
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual Task* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
};
}
namespace GUI {
class HeadPreset {
public:
    int pad0[0x60 / 4];
    HeadPreset();
    ~HeadPreset();
};
class ComposeMorphTask : public Multithreading::Task {
public:
    int pad4[1];
    int* unk8;
    int pad10[(0x1c - 0x0c) / 4];
    HeadPreset headPreset;
    Multithreading::SynchSafePointer sync;
    int unk84;
    int unk88;
    Multithreading::Event event;
    ComposeMorphTask(void* headPartsSlot, void* partNamesSlot);
    virtual ~ComposeMorphTask();
    virtual int Execute(float unused);
    static void ReloadPartModel(void* model, void* newPartNames, void* storedPartNames);
};
}


// constructor 0x007C0AC0: HeadPreset at +0x1C, SynchSafePointer at +0x7C, +0x84, +0x88, Event (4 bytes) at +0x8C; the allocation
// 0x007C12BB pushes 0x90
typedef char ComposeMorphTask_size[sizeof(GUI::ComposeMorphTask) == 0x90 ? 1 : -1];

namespace std {
template<class T> class vector { public: unsigned int size(); };
}

namespace std {
class wstring {
public:
    int pad[7];
    wstring() {}
    wstring(const wchar_t* s);
    ~wstring();
    operator const wchar_t*() const { return (const wchar_t*)this; }
};
}

namespace ECBase {
class ECString {
public:
    int pad0[7];
    bool operator!=(ECString* other);
};
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int pad0;
    T* begin;
    T* end;
    void* VectorAtOrEmpty(unsigned int index);
    unsigned int size();
    void* operator=(void* other);
};
}

class Core { public: template<class T> T* VectorAtOrEmpty(unsigned int index); };

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    virtual void* vf0();
    virtual void* vf1();
    virtual void* vf2();
    virtual void* vf3();
    virtual void* vf4();
    virtual void* vf5();
    virtual void* vf6();
    virtual void* vf7();
    virtual void* vf8();
    virtual void* vf9();
    virtual void* vfA();
    virtual void* Lookup(void* names, std::wstring* key, int a, int b, int c);
    static GraphicsStructuresManager* Get();
};
}

namespace GUI {
class PartModel {
public:
    virtual ~PartModel();
};
}

namespace General {
class SafePointer {
public:
    void* Assign(void* target);
};
}

namespace std {
template<class C> struct char_traits {};
}

namespace std {
template<class C> struct allocator {};
}

namespace std {
class ios_base {
public:
    int pad0[0x28 / 4];
    int state28;
    void clear(int state, bool reraise);
    ~ios_base();
};
}

namespace std {
template<class C, class T> class basic_ostream {
public:
    basic_ostream& operator<<(unsigned int value);
};
}

namespace std {
template<class C, class T>
basic_ostream<C, T>& operator<<(basic_ostream<C, T>& os, const C* text);
}

namespace std {
template<class C, class T, class A> class basic_stringstream {
public:
    int pad0[0x88 / 4];
    basic_stringstream();
    ~basic_stringstream() { ((ios_base*)this)->~ios_base(); }
};
}

typedef std::basic_ostream<wchar_t, std::char_traits<wchar_t> > WOstream;

typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > WStringStream;

class ResourceHandle {
public:
    void operator=(void* p);
};

class StreamBufStub {
public:
    std::wstring FUN_004D2660();
};

class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(int a, const wchar_t* b, void* c);
};

class PartModelHolder {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC();
    virtual void* vfE0(); virtual void* vfE4();
};

