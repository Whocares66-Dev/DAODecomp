#pragma once
#include <Multithreading/Mutex.h>
namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}
namespace Resources {
class Resources {
public:
    int pad[4];
    Resources();
    ~Resources();
    int State();
};
}
namespace Multithreading {
class SynchSafePointer {
public:
    void* target;
    int pad[1];
    SynchSafePointer(void* object);
    ~SynchSafePointer();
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
namespace TexManager {
class TextureLoadTask : public Multithreading::Task {
public:
    int pad0[5];
    std::wstring text;
    Multithreading::SynchSafePointer sync;
    int unk3C;
    bool flag40;
    Resources::Resources res;
    TextureLoadTask();
    virtual ~TextureLoadTask();
    virtual int Execute(float unused);
};
}
