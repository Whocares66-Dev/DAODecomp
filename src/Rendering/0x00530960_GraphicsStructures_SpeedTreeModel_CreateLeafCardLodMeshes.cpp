// Candidate for 0x00530960 GraphicsStructures::SpeedTreeModel::CreateLeafCardLodMeshes

#include "FixedArray.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/SpeedTreeModel/LodMeshArray.h"  // verified class header (tools/adopt.py)
class CSpeedTreeRT {
public:
    unsigned int GetNumLeafLodLevels();
};

namespace GraphicsStructures {

class SpeedTreeModelLayout {
public:
    int pad0[0x56c / 4];
    void* leafVertexElements;
    int pad1[(0x58c - 0x570) / 4];
    FixedArray<void*> leafIndices;
    int pad2[(0xac4 - 0x594) / 4];
    int* lodCounts;
    void CreateLeafCardLodMeshes(void* buffer, unsigned int baseOffset);
};

// FUNCTION: 0x00530960
void SpeedTreeModelLayout::CreateLeafCardLodMeshes(void* buffer, unsigned int baseOffset)
{
    unsigned int count = ((CSpeedTreeRT*)this)->GetNumLeafLodLevels();
    Graphics::GraphicsDriver* renderer = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    int running = 0;
    leafIndices.Resize(count);
    unsigned int i = 0;
    if (count > 0) {
        do {
            int n = lodCounts[i];
            void* r = 0;
            if (n != 0) {
                r = renderer->CreateBatch(buffer, n * 3, 0, baseOffset + running, leafVertexElements, 0);
            }
            running += lodCounts[i] * 3;
            void** p;
            if (i >= leafIndices.count) {
                p = &SpeedTreeModel::LodMeshArray::s_default;
            } else {
                p = (void **)(leafIndices.Data() + i);
            }
            i = i + 1;
            *p = r;
        } while (i < count);
    }
}

}
