namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

class Resource;

namespace ECResMan {
class ResourceSource {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual bool Probe(void* bytes, unsigned int size);
    bool Lock(bool block);
    bool Unlock();
};

std::wstring GetFileExtension(void* r);
}

class Processor {
public:
    virtual void vf0();
    virtual char Process(void* bytes, unsigned int size, Resource* r, void** out1, void** out2);
    virtual void vf8();
    virtual bool IsDone();
};

class Resource {
public:
    void ReadOnFirstUse();
    static void* FindProcessor(void* extension);
    char pad0[0x1c];
    ECResMan::ResourceSource* source;  // +0x1C
    void* bytes;                       // +0x20
    int unk24;                         // +0x24
    int unk28;                         // +0x28
    unsigned int fileSize;             // +0x2C
    unsigned int length;               // +0x30
    int state;                         // +0x34
    char pad1[4];
    bool borrowed;                     // +0x3C
    bool read;                         // +0x3D
};

void operator_delete(void* p);

// FUNCTION: 0x004BE950
void Resource::ReadOnFirstUse() {
    if (read) {
        return;
    }
    if (!source->Lock(false)) {
        return;
    }
    if (source->Probe(bytes, fileSize)) {
        char raw[8];
        void** out = (void**)raw;
        out[0] = 0;
        out[1] = 0;
        std::wstring ext = ECResMan::GetFileExtension(this);
        Processor* proc = (Processor*)FindProcessor(&ext);
        if (proc == 0) {
            state = 2;
        } else {
            void* o1 = 0;
            void* o2 = 0;
            if (proc->Process(bytes, fileSize, this, &o1, &o2) == 1) {
                if (!proc->IsDone()) {
                    if (!borrowed) {
                        void* old = bytes;
                        operator_delete(old);
                    }
                    bytes = o1;
                }
                state = 2;
            } else {
                state = 3;
            }
        }
    } else {
        state = 3;
    }
    read = true;
    source->Unlock();
}
