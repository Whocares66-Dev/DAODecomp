#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/IObjectNodeMesh.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"


namespace Graphics {
class MaterialObjectInstance {
public:
    void SetParameter(const ECBase::ECString& name, void* value, int index);
};


}

namespace GraphicsStructures {


class ObjectNodeMesh : public Graphics::IRenderableNode, public IObjectNodeMesh {
};
}

// FUNCTION: 0x00559E10
bool GraphicsStructures::IObjectNodeMesh::SetColor(void* value)
{
    __assume(this != 0);
    ObjectNodeMesh* self = static_cast<ObjectNodeMesh*>(this);
    Graphics::MaterialObjectInstance* m = (Graphics::MaterialObjectInstance*)self->GetMaterialInstance();
    if (m != 0) {
        m->SetParameter(L"color", value, 0);
    }
    return true;
}
