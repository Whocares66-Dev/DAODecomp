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
    ~SynchSafePointer();
};

class Mutex {
public:
    void Unlock();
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

namespace Graphics {
class Texture {
public:
    void LockMutex();
};
}

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class Stub {
public:
    void* GetDword_0x0();
    void SetDword_0xC(int v);
};

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    Multithreading::SynchSafePointer LoadTextureResource(void* name, void* res, int zero, int unk);
};

class TextureLoadTask : public Multithreading::Task {
public:
    int pad0[5];
    std::wstring text;
    Multithreading::SynchSafePointer sync;
    int unk3C;
    bool flag40;
    Resources::Resources res;
public:
    TextureLoadTask();
    virtual ~TextureLoadTask();
    virtual int Execute(float unused);
};
}

// FUNCTION: 0x0084A930
int TexManager::TextureLoadTask::Execute(float unused) {
    if (res.State() == 1) {
        return 2;
    }
    if (res.State() == 2) {
        TexManager::TextureManager* tm = TexManager::TextureManager::Get();
        Multithreading::SynchSafePointer local = tm->LoadTextureResource(&text, &res, 0, unk3C);
        if (local.target != 0) {
            Stub* s = (Stub*)((Stub*)&local)->GetDword_0x0();
            *((unsigned char*)s + 8) = 0;
            Graphics::Texture* t = (Graphics::Texture*)((Stub*)&sync)->GetDword_0x0();
            t->LockMutex();
            int v = ((SmartData::Attribute*)((Stub*)&local)->GetDword_0x0())->Get();
            ((Stub*)((Stub*)&sync)->GetDword_0x0())->SetDword_0xC(v);
            s = (Stub*)((Stub*)&sync)->GetDword_0x0();
            *((unsigned char*)s + 8) = 1;
            Multithreading::Mutex* m = (Multithreading::Mutex*)((Stub*)&sync)->GetDword_0x0();
            m->Unlock();
        }
    }
    flag40 = true;
    return 3;
}
