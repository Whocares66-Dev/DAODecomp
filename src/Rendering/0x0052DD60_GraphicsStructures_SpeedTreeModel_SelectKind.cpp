// The geometry header models the enclosing class as a namespace.
#include "GraphicsStructures/SpeedTreeModel.h"
#define SpeedTreeModel SpeedTreeModelTypes
#include "GraphicsStructures/SpeedTreeModel/KindGeometry.h"
#undef SpeedTreeModel
namespace GraphicsStructures {


// FUNCTION: 0x0052DD60
bool SpeedTreeModel::SelectKind(int kind)
{
    void* mat;
    KindGeometry* geo;
    selectedKind = kind;
    if (!(kindMask & kind)) { currentGeometry = 0; return false; }
        switch (kind) {
        case 1:
            mat = branchMaterial;
            geo = &branchGeometry;
            break;
        case 2:
            mat = frondMaterial;
            geo = &frondGeometry;
            break;
        default:
            goto check;
        case 4:
            mat = leafCardMaterial;
            geo = &leafCardGeometry;
            break;
        case 8:
            mat = leafMeshMaterial;
            geo = &leafMeshGeometry;
            break;
        }
        currentGeometry = geo;
        selectedMaterial = (Graphics::MaterialObjectInstance *)(mat);
check:
    if (!currentGeometry->indices.count) { currentGeometry = 0; return false; }
    return true;

}

}
