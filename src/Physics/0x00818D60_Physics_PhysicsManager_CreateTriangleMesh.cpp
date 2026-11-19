// Candidate for 0x00818D60 Physics::PhysicsManager::CreateTriangleMesh.

namespace Physics {

class StreamBuffer {
public:
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    ~StreamBuffer() { unk0 = 0; }
};

class MemoryReadStream {
public:
    StreamBuffer buffer;
};

class MemoryStream {
public:
    MemoryReadStream MakeReadStream();
};

class IStreamConsumer {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void* unk20(const MemoryReadStream& readStream);
};

class PhysicsManager {
public:
    void* CreateTriangleMesh(void* stream);
private:
    int pad0[10];
    IStreamConsumer* unk28;
};

}

// FUNCTION: 0x00818D60
void* Physics::PhysicsManager::CreateTriangleMesh(void* stream) {
    return unk28->unk20(((MemoryStream*)stream)->MakeReadStream());
}
