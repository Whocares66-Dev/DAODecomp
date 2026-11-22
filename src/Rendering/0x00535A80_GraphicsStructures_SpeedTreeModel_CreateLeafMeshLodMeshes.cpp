// Candidate for 0x00535A80 GraphicsStructures::SpeedTreeModel::CreateLeafMeshLodMeshes

#include "GraphicsStructures/SpeedTreeModel/LodMeshArray.h"  // verified class header (tools/adopt.py)
namespace std {
template<class T> class vector {
public:
    void push_back(const T& v);
};
}

class CSpeedTreeRT {
public:
    unsigned int GetNumLeafLodLevels();
};

class Renderer {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual unsigned int vf58(void* data, unsigned int size, int a, int b);
    virtual void vf5C();
    virtual unsigned int vf60(unsigned int indexBuffer, void* buffer, int count, unsigned int a4,
                              unsigned int offset, unsigned int a6, unsigned int a7, void* elements,
                              unsigned int vertexCount, unsigned int a10, unsigned int a11);
};

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual Renderer* GetRenderer();
    static D3DGraphicsDriverManager* Get();
};
}

template<class T> class FixedArray {
public:
    T* data;
    unsigned int count;
    void Resize(unsigned int n);
};

namespace GraphicsStructures {

class SpeedTreeModelLayout {
public:
    int pad0[0x72c / 4];
    void* leafMeshVertexElements;
    int pad1a;
    unsigned int leafMeshVertexCount;
    int pad1[(0x74c - 0x738) / 4];
    FixedArray<unsigned int> leafMeshIndices;
    int pad2[(0xab8 - 0x754) / 4];
    int field_0xAB8;
    int* field_0xABC;
    int* field_0xAC0;
    int pad3[(0xd3c - 0xac4) / 4];
    std::vector<void*> indexBufferHandles;
    void CreateLeafMeshLodMeshes(void* buffer, unsigned int baseOffset);
};

// FUNCTION: 0x00535A80
void SpeedTreeModelLayout::CreateLeafMeshLodMeshes(void* buffer, unsigned int baseOffset)
{
    unsigned int count = ((CSpeedTreeRT*)this)->GetNumLeafLodLevels();
    Renderer* renderer = D3DDriver::D3DGraphicsDriverManager::Get()->GetRenderer();
    leafMeshIndices.Resize(count);
    unsigned int i = 0;
    if (count > 0) {
        do {
            unsigned int mesh = 0;
            if (field_0xAC0 != 0) {
                int n;
                if (i < count - 1) {
                    n = field_0xAC0[i + 1] - field_0xAC0[i];
                } else {
                    n = field_0xAB8 - field_0xAC0[i];
                }
                if (n != 0) {
                    mesh = renderer->vf58(field_0xABC + field_0xAC0[i], n * 4, 2, 1);
                    indexBufferHandles.push_back((void*)mesh);
                    mesh = renderer->vf60(mesh, buffer, n, 0, baseOffset, 0, 0, leafMeshVertexElements, leafMeshVertexCount, 0, 0);
                }
            }
            unsigned int* dest;
            if (i >= leafMeshIndices.count) {
                dest = reinterpret_cast<unsigned int*>(&SpeedTreeModel::LodMeshArray::s_default);
            } else {
                dest = leafMeshIndices.data + i;
            }
            *dest = mesh;
            i = i + 1;
        } while (i < count);
    }
}

}
