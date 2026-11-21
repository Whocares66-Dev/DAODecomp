#pragma once

class ResourceHandle { public: ResourceHandle& operator=(const ResourceHandle&); int unk0; };
namespace Multithreading {
template <class T> class SynchSafePointer : public ResourceHandle {
public:
    SynchSafePointer(void* object);
    void Release();
    using ResourceHandle::operator=;
};
}
namespace GraphicsStructures {
class MeshBuilderGFF {
public:
    virtual ~MeshBuilderGFF();
    MeshBuilderGFF(void* owner);
    bool Load(const void*);
    Multithreading::SynchSafePointer<int> MeshBuilderGFF_data;
    int unk8;
    void* unk0C;
};
}
