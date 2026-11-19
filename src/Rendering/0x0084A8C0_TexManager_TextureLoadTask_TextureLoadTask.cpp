// Candidate for 0x0084A8C0 TexManager::TextureLoadTask::~TextureLoadTask.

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
    ~Resources();
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    int pad[4];
    ~SynchSafePointer();
};

class Task {
public:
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
    Resources::Resources res;
public:
    virtual ~TextureLoadTask();
    virtual int Execute(float unused);
};
}

// FUNCTION: 0x0084A8C0
TexManager::TextureLoadTask::~TextureLoadTask() {
}
