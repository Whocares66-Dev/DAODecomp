#pragma once

namespace GraphicsStructures {
namespace SpeedTreeModel {
class LodMeshArray {
public:
    void* GetAt(unsigned int index);
    static void* s_default;
    void** data;  // +0x0 own, 1 files
    unsigned int count;  // +0x4 own, 1 files
};
}
}
