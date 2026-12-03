#include "GraphicsStructures/SpeedTreeModel.h"
#include "GraphicsStructures/LeafLod.h"
#include "GraphicsStructures/VertexElement.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "SmartData/Attribute.h"
#include "Graphics/MaterialSemantic.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"           // verified class header (tools/adopt.py)
#include "Math/VectorUA4f.h"           // verified class header (tools/adopt.py)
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
__forceinline Graphics::MaterialObjectInstance *CreateMaterialInstance(Graphics::MaterialObjectManager *manager,
                                                                       const ECBase::ECString &name)
{
    return static_cast<Graphics::MaterialObjectInstance *>(
        manager->CreateInstance(const_cast<ECBase::ECString *>(&name)));
}

} // namespace

__forceinline void CopyVector(Math::VectorUA4f *dst, const Math::VectorUA4f &src)
{
    dst->Math::VectorUA4f::VectorUA4f(&src);
}

template __declspec(noinline) void std::vector<Math::Float4>::resize(size_type);

namespace GraphicsStructures
{

void GraphicsStructures::SpeedTreeModel::ScaleExtent(float *colors, float scale)
{
    if (colors)
    {
        colors[3] = scale * colors[3];
        colors[4] = scale * colors[4];
        colors[5] = scale * colors[5];
    }
}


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
static __forceinline const VertexElement &ElementAt(const SpeedTreeModel::KindGeometry &geom, int index)
{
    return static_cast<const VertexElement *>(geom.vertexElements)[index];
}

static __forceinline void WriteWindAttribute(void *dest, const SpeedTreeModel::KindGeometry &geom,
                                             const CSpeedTreeRT::SGeometry::IndexedGeometry &sdk, int e)
{
    for (unsigned int i = 0; i < geom.vertexCount; ++i)
    {
        float *v =
            reinterpret_cast<float *>(static_cast<char *>(dest) + (ElementAt(geom, e).offset + geom.vertexSize * i));
        v[0] = static_cast<float>(sdk.windMatrixIndices[0][i]);
        v[1] = sdk.windWeights[0][i];
        v[2] = static_cast<float>(sdk.windMatrixIndices[1][i]);
        v[3] = sdk.windWeights[1][i];
    }
}

static __forceinline void CopyAttribute(void *dest, const SpeedTreeModel::KindGeometry &geom, const void *source,
                                        unsigned int size, int e)
{
    for (unsigned int i = 0; i < geom.vertexCount; ++i)
    {
        memcpy(static_cast<char *>(dest) + (ElementAt(geom, e).offset + geom.vertexSize * i),
               static_cast<const char *>(source) + size * i, size);
    }
}

static __forceinline bool IsMapped(const Map<int, int> &kinds, int index)
{
    return static_cast<unsigned char>(kinds.entries.count(index)) != 0;
}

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
struct BillboardTexCoord
{
    float u0, v0, u1, v1;
};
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
__forceinline const Math::VectorUA4f &ShaderVector(const float (&components)[4])
{
    return reinterpret_cast<const Math::VectorUA4f &>(components);
}

__forceinline const Math::VectorUA4f &ShaderVector(const Math::VectorUA4f &value)
{
    return value;
}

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

int GraphicsStructures::SpeedTreeModel::s_instanceCount;
