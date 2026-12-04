#include "GraphicsStructures/SpeedTreeModel.h"
#include "GraphicsStructures/LeafLod.h"
#include "GraphicsStructures/VertexElement.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "SmartData/Attribute.h"
#include "Graphics/MaterialSemantic.h"
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "Math/Float4.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialPass.h"
#include "Graphics/MaterialTechnique.h"
#include <string.h>
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Math/Vector3.h"
#include "SpeedTree.h"
#include <d3d9.h>
#include <math.h>

namespace Math
{
void FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count);
}

namespace Graphics
{
unsigned __int64 ParseMaterialCategory(const wchar_t *name);
}

extern float g_cutoffFade;

namespace String
{
void __cdecl StripPathAndExtension(ECBase::ECString *s);
}

namespace
{

} // namespace

__forceinline void CopyVector(Math::VectorUA4f *dst, const Math::VectorUA4f &src)
{
    dst->Math::VectorUA4f::VectorUA4f(&src);
}

template __declspec(noinline) void std::vector<Math::Float4>::resize(size_type);

namespace GraphicsStructures
{

static const unsigned int leafElementSize = 4 * sizeof(unsigned short);

} // namespace GraphicsStructures

namespace GraphicsStructures
{

} // namespace GraphicsStructures

namespace GraphicsStructures
{

} // namespace GraphicsStructures

namespace GraphicsStructures
{

} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x00532830
void *SpeedTreeModel::CreateInstance()
{
    SpeedTreeInstance *p = new SpeedTreeInstance(this, instanceCount);
    instanceCount = instanceCount + 1;
    return p;
}

} // namespace GraphicsStructures

typedef std::map<int, int>::_Mybase IntMapTree;
template __declspec(noinline) IntMapTree::size_type IntMapTree::count(const int &) const;

namespace GraphicsStructures
{

} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

extern Math::Vector4f g_treeColorLevelTint;

namespace GraphicsStructures
{
namespace
{
} // namespace

} // namespace GraphicsStructures

namespace GraphicsStructures
{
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
} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace SpeedTree
{
extern Math::VectorUA4f CameraAngles;
}

namespace
{

// VC8 places these strings in two different regions of the EH frame.
// The storage element types retain the original /GS classification.
template <class Unit> class StackMaterialString
{
  public:
    __forceinline StackMaterialString()
    {
        Get().ECBase::ECString::ECString();
    }
    explicit __forceinline StackMaterialString(const wchar_t *text)
    {
        Get().ECBase::ECString::ECString(text);
    }
    explicit __forceinline StackMaterialString(const char *text)
    {
        Get().ECBase::ECString::ECString(text);
    }
    __forceinline ~StackMaterialString()
    {
        Get().~ECString();
    }
    __forceinline ECBase::ECString &Get()
    {
        return *reinterpret_cast<ECBase::ECString *>(storage);
    }

  private:
    StackMaterialString(const StackMaterialString &);
    StackMaterialString &operator=(const StackMaterialString &);
    Unit storage[sizeof(ECBase::ECString) / sizeof(Unit)];
};
} // namespace

namespace GraphicsStructures
{
} // namespace GraphicsStructures
