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
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    int pad[3];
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
    bool flag40;
    Resources::Resources res;
public:
    TextureLoadTask();
    virtual ~TextureLoadTask();
    virtual int Execute(float unused);
};
}

// FUNCTION: 0x0084A840
TexManager::TextureLoadTask::TextureLoadTask() : Multithreading::Task(5), sync((void*)0), flag40(false) {
}
