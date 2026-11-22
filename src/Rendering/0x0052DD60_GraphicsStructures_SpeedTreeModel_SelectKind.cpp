// The geometry header models the enclosing class as a namespace.
#define SpeedTreeModel SpeedTreeModelTypes
#include "GraphicsStructures/SpeedTreeModel/KindGeometry.h"
#undef SpeedTreeModel
namespace GraphicsStructures {

class SpeedTreeModel {
public:
    typedef SpeedTreeModelTypes::KindGeometry KindGeometry;
    int pad0[0x1ec / 4];
    KindGeometry branchGeometry;
    KindGeometry frondGeometry;
    KindGeometry leafCardGeometry;
    KindGeometry leafMeshGeometry;
    char pad1[0xaac - 0x8ec];
    unsigned int kindMask;
    char pad2[0xba0 - 0xab0];
    KindGeometry* currentGeometry;
    int selectedKind;
    char pad3[0xd28 - 0xba8];
    void* branchMaterial;
    void* frondMaterial;
    void* leafCardMaterial;
    void* leafMeshMaterial;
    void* selectedMaterial;
    bool SelectKind(int kind);
};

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
        selectedMaterial = mat;
check:
    if (!currentGeometry->indices._Count) { currentGeometry = 0; return false; }
    return true;

}

}
