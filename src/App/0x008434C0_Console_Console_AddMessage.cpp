#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

namespace std {
template<class T> class vector {
public:
    int pad[4];
    void push_back(const T& v);
};
}

namespace Multithreading {

class ScopedLock {
public:
    unsigned char unk0;
    Mutex* mutex;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    bool Unlock();
};
}

namespace Console {

class ConsoleString {
public:
    int pad0[(0x3c - 4) / 4];
    ConsoleString(const void* text, float timeToLive);
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual int slot4();
};

struct ConsoleText {
    int unk0;
    void* ptr;
    int pad[3];
    int size;
    unsigned int cap;
};

struct Pos {
    int x;
    int y;
    Pos(int a, int b) { x = a; y = b; }
};

class Console {
public:
    int pad0[0x58 / 4];
    std::vector<unsigned int> unk58;
    std::vector<unsigned int> unk68;
    int pad1[(0x118 - 0x78) / 4];
    Multithreading::Mutex unk118;
    int AddMessage(void* text, int x, int y, float seconds);
    __forceinline int StoreMessage(ConsoleString* s, int x, int y, float& seconds);
};
}

// A value parameter supplies the insertion slot; keep the result pointer across vector calls.
__forceinline int Console::Console::StoreMessage(ConsoleString* s, int x, int y, float& seconds)
{
    ConsoleString* saved = s;
    Pos* p = new Pos(x, y);
    *(unsigned int*)&seconds = (unsigned int)p;
    Multithreading::ScopedLock lock(&unk118, false);
    lock.Lock(-1);
    unk58.push_back((unsigned int&)s);
    unk68.push_back((unsigned int&)seconds);
    lock.Unlock();
    return saved->slot4();
}
// FUNCTION: 0x008434C0
int Console::Console::AddMessage(void* text, int x, int y, float seconds)
{
    void* src = text;
    if (((ConsoleText*)src)->size == 0) {
        return -1;
    }
    ConsoleString* s = new ConsoleString((((ConsoleText*)src)->cap >= 8) ? ((ConsoleText*)src)->ptr : (void*)((char*)src + 4), seconds);
    return StoreMessage(s, x, y, seconds);
}
