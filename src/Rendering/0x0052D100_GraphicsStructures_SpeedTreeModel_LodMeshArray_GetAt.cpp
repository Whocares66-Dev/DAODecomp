// Candidate for 0x0052D100 GraphicsStructures::SpeedTreeModel::LodMeshArray::GetAt.

namespace GraphicsStructures {
namespace SpeedTreeModel {
class LodMeshArray {
public:
    void* GetAt(unsigned int index);
    void** data;
    unsigned int count;
    static void* s_default;
};
}
}

// FUNCTION: 0x0052D100
void* GraphicsStructures::SpeedTreeModel::LodMeshArray::GetAt(unsigned int index)
{
    if (index >= count) {
        return &s_default;
    }
    return (void*)((char*)data + index * 4);
}
