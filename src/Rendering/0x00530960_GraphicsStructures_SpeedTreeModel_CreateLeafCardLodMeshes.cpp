#include "GraphicsStructures/SpeedTreeModel.h"

#include "GraphicsStructures/SpeedTreeModel/LodMeshArray.h"  // verified class header (tools/adopt.py)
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
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void* DrawLeafCards(void* buffer, unsigned int count3, unsigned int zero, unsigned int offset, void* elements, unsigned int flags);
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

namespace GraphicsStructures {

// FUNCTION: 0x00530960
void SpeedTreeModel::CreateLeafCardLodMeshes(void* buffer, unsigned int baseOffset)
{
    unsigned int count = GetNumLeafLodLevels();
    Renderer* renderer = D3DDriver::D3DGraphicsDriverManager::Get()->GetRenderer();
    int running = 0;
    leafCardGeometry.indices.Resize(count);
    unsigned int i = 0;
    if (count > 0) {
        do {
            int n = lodCounts[i];
            void* r = 0;
            if (n != 0) {
                r = renderer->DrawLeafCards(buffer, n * 3, 0, baseOffset + running, leafCardGeometry.vertexElements, 0);
            }
            running += lodCounts[i] * 3;
            void** p;
            if (i >= leafCardGeometry.indices.count) {
                p = &SpeedTreeModel::LodMeshArray::s_default;
            } else {
                p = (void**)leafCardGeometry.indices.data + i;
            }
            i = i + 1;
            *p = r;
        } while (i < count);
    }
}

}
