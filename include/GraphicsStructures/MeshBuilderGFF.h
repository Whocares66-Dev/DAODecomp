#pragma once
#include "ResourceHandle.h"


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
    void* unk0C;
};
}
