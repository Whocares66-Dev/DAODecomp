// Candidate for 0x00535A80 GraphicsStructures::SpeedTreeModel::CreateLeafMeshLodMeshes

#include <vector>
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "FixedArray.h"
#include "GraphicsStructures/SpeedTreeModel/LodMeshArray.h"  // verified class header (tools/adopt.py)

class CSpeedTreeRT {
public:
    unsigned int GetNumLeafLodLevels();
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
    Graphics::GraphicsDriver* renderer = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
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
                    mesh = (unsigned int)renderer->CreateIndexStream(field_0xABC + field_0xAC0[i], n * 4, 2, 1);
                    indexBufferHandles.push_back((void*)mesh);
                    mesh = (unsigned int)renderer->CreateIndexedBatch((void*)mesh, buffer, n, 0, baseOffset, 0, 0, leafMeshVertexElements, leafMeshVertexCount, 0, 0);
                }
            }
            unsigned int* dest;
            if (i >= leafMeshIndices.count) {
                dest = reinterpret_cast<unsigned int*>(&SpeedTreeModel::LodMeshArray::s_default);
            } else {
                dest = (unsigned int *)(leafMeshIndices.Data() + i);
            }
            *dest = mesh;
            i = i + 1;
        } while (i < count);
    }
}

}
