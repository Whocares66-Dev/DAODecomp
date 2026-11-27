#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/GraphicsDriver.h"
#include "CSpeedTreeRT.h"
#include "GraphicsStructures/SpeedTreeModel.h"
#include <windows.h>
// The header models the enclosing classes as namespaces. Give those scopes
// distinct names here so the destructor can declare the actual classes.
#define CSpeedTreeRT CSpeedTreeRTTypes
#define SpeedTreeModel SpeedTreeModelTypes
#include "GraphicsStructures/SpeedTreeModel/KindGeometry.h"  // verified class header (tools/adopt.py)
#undef SpeedTreeModel
#undef CSpeedTreeRT

#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

namespace Graphics {
GraphicsDriver* GetSubmitDriver();
}


namespace GraphicsStructures {

// FUNCTION: 0x00535850
SpeedTreeModel::~SpeedTreeModel()
{

    if (branchMaterial != 0) delete branchMaterial;
    Graphics::MaterialObjectInstance* m = frondMaterial;
    branchMaterial = 0;
    if (m != 0) delete m;
    m = leafCardMaterial;
    frondMaterial = 0;
    if (m != 0) delete m;
    m = leafMeshMaterial;
    leafCardMaterial = 0;
    if (m != 0) delete m;
    leafMeshMaterial = 0;
    s_instanceCount--;
    ReleaseAllGeometry();
    Graphics::GraphicsDriver* volatile driver = Graphics::GetSubmitDriver();
    unsigned int count = indexBufferHandles.size();
    for (unsigned int i = 0; i < count; ++i) {
        void** h = indexBufferHandles.GetOrDefault(i);
        driver->DestroyStream((Graphics::RenderStream *)(*h));
    }
}

}





