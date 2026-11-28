#include "GraphicsStructures/VertexElement.h" // verified class header (tools/adopt.py)
// The geometry header represents the enclosing SDK and model classes as
// namespaces.
#define CSpeedTreeRT SpeedTreeSdkTypes
#define SpeedTreeModel SpeedTreeModelTypes
#include "GraphicsStructures/SpeedTreeModel/KindGeometry.h" // verified class header (tools/adopt.py)
#undef SpeedTreeModel
#undef CSpeedTreeRT

#include <map>
#include "Stub.h"
__declspec(noinline) bool Stub::MapIntIntInsert(const int &key, const int &value)
{
    return ((std::map<int, int> *)this)->insert(std::pair<int, int>(key, value)).second;
}
class CSpeedTreeRT
{
  public:
    void GetGeometry(void *sdk, int kind);
    int GetBranchLightingMethod();
    int GetBranchWindMethod();
};
namespace GraphicsStructures
{
// These helpers write the fields supplied by the verified VertexElement header.
__forceinline int SetVertexElement(VertexElement &element, int off, int format, int semantic, const int &index = 0)
{
    element.type = format;
    element.usage = semantic;
    element.method = 0;
    element.offset = off;
    element.stream = 0;
    element.usageIndex = index;
    switch (format)
    {
    case 1:
        return 8;
    case 3:
        return 16;
    case 4:
        return 4;
    case 16:
        return 8;
    default:
        return 0;
    }
}
__forceinline int SetTextureVertexElement(VertexElement &element, int off, int format, int semantic, const int &index)
{
    element.method = 0;
    element.stream = 0;
    element.type = format;
    element.usageIndex = index;
    element.usage = semantic;
    element.offset = off;
    return 8;
}
class SpeedTreeModel : public CSpeedTreeRT
{
  public:
    typedef SpeedTreeModelTypes::KindGeometry KindGeometry;
    int pad0[0x1ec / 4];
    KindGeometry branchGeometry, frondGeometry, leafCardGeometry, leafMeshGeometry, billboardGeometry;
    unsigned int kindMask;
    void BuildGeometry(int kind);
    void BuildLeafVertexElements(unsigned int kind);
};
// FUNCTION: 0x005339E0
void SpeedTreeModel::BuildGeometry(int kind)
{
    KindGeometry *geom;
    unsigned char *sdk;
    int texCoord;
    VertexElement *elements;
    VertexElement *elem;
    unsigned int count;
    int size;
    int offset;
    switch ((volatile int &)kind)
    {
    case 1:
        GetGeometry((unsigned char *)&branchGeometry.sdkGeometry, 1);
        geom = &branchGeometry;
        sdk = (unsigned char *)&branchGeometry.sdkGeometry;
        goto common;
    case 2:
        GetGeometry((unsigned char *)&frondGeometry.sdkGeometry, 2);
        geom = &frondGeometry;
        sdk = (unsigned char *)&frondGeometry.sdkGeometry + 0x60;
    common:
        geom->vertexSize = 0;
        count = *(unsigned int *)(sdk + 0x10);
        offset = 0;
        texCoord = 0;
        geom->vertexCount = count;
        if (!count)
            break;
        kindMask |= (volatile int &)kind;
        elements = new VertexElement[14];
        count = 0;
        if (*(int *)(sdk + 0x24))
        {
            size = SetVertexElement(elements[count], offset, 16, 0);
            ++count;
            offset += size;
            geom->vertexSize += size;
        }
        if (GetBranchLightingMethod() == 1)
        {
            size = SetVertexElement(elements[count], offset, 4, 10);
            ++count;
            offset += size;
            geom->vertexSize += size;
        }
        else
        {
            if (*(int *)(sdk + 0x18))
            {
                size = SetVertexElement(elements[count], offset, 16, 3);
                ++count;
                offset += size;
                geom->vertexSize += size;
            }
            if (*(int *)(sdk + 0x1c))
            {
                size = SetVertexElement(elements[count], offset, 16, 7);
                ++count;
                offset += size;
                geom->vertexSize += size;
            }
            if (*(int *)(sdk + 0x20))
            {
                size = SetVertexElement(elements[count], offset, 16, 6);
                ++count;
                offset += size;
                geom->vertexSize += size;
            }
        }
        if (GetBranchWindMethod() == 0)
        {
            size = SetVertexElement(elements[count], offset, 3, 5);
            ++count;
            offset += size;
            geom->vertexSize += size;
            texCoord = 1;
        }
        if (*(int *)(sdk + 0x40))
        {
            size = SetVertexElement(elements[count], offset, 1, 5, texCoord);
            kind = 0;
            ((Stub *)&geom->elementKinds)->MapIntIntInsert(texCoord, kind);
            ++texCoord;
            geom->vertexSize += size;
            ++count;
            offset += size;
        }
        if (*(int *)(sdk + 0x48))
        {
            size = SetTextureVertexElement(elements[count], offset, 1, 5, texCoord);
            kind = 2;
            ((Stub *)&geom->elementKinds)->MapIntIntInsert(texCoord, kind);
            ++texCoord;
            geom->vertexSize += size;
            ++count;
            offset += size;
        }
        if (*(int *)(sdk + 0x44))
        {
            size = SetTextureVertexElement(elements[count], offset, 1, 5, texCoord);
            kind = 1;
            ((Stub *)&geom->elementKinds)->MapIntIntInsert(texCoord, kind);
            ++texCoord;
            geom->vertexSize += size;
            ++count;
            offset += size;
        }
        elem = elements + count;
        size = SetVertexElement(*elem, offset, 1, 5, texCoord);
        kind = 7;
        ((Stub *)&geom->elementKinds)->MapIntIntInsert(texCoord, kind);
        geom->vertexSize += size;
        elem[1].stream = -1;
        geom->vertexElements = elements;
        break;
    case 4:
        BuildLeafVertexElements(4);
        break;
    case 8:
        BuildLeafVertexElements(8);
        break;
    case 0x100:
        GetGeometry((unsigned char *)&billboardGeometry.sdkGeometry, 8);
        kindMask |= 0x100;
        break;
    }
}
} // namespace GraphicsStructures
