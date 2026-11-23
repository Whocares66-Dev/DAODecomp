#pragma once
#include "ResourceHandle.h"


namespace GraphicsStructures {
class MeshBuilderGFF {
public:
    virtual ~MeshBuilderGFF();
    MeshBuilderGFF(void* owner);
    bool Load(const void*);
    ResourceHandle MeshBuilderGFF_data;
    void* unk0C;
};
}
