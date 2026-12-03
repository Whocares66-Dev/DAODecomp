// The original translation unit of the object 0x004F85D0..0x004F93A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialParameterNames.h"
#include "Graphics/Texture.h"
#include "TexManager/TextureManager.h"
#include "Math/Matrix4x4f.h"
#include "Math/Float4.h"
#include "Graphics/MaterialParam.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "Graphics/MaterialArtVector4f.h"
#include "Graphics/MaterialArtFloat.h"
#include "Graphics/MaterialArtMatrix4x4f.h"
#include "Math/VectorUA4f.h"
#include "Eclipse/IGraphicsInternal.h"
#include "ECBase/ECString.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialObjectBuilderXML2.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Resources.h"
#include "Graphics/MaterialManager.h"

typedef std::map<unsigned int, Math::Float4> VectorDefaultTree;

template __declspec(noinline) void std::vector<Math::Float4>::resize(size_type newSize);

extern const unsigned int DAT_00AF046C;

typedef Map<unsigned int, Multithreading::SynchSafePointer<int> > TextureMap;

// TextureParameterMap has the same tree, default key and default handle as this
// Map instantiation.
static __forceinline TextureMap &AsTextureMap(Graphics::TextureParameterMap &textures)
{
    return reinterpret_cast<TextureMap &>(textures);
}

namespace XMLParser2
{
IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);

void __cdecl DestroyXMLParser(IXMLParser *parser);

} // namespace XMLParser2

// FUNCTION: 0x004F9390
Multithreading::SynchSafePointer<Graphics::Material> *Graphics::MaterialObject::GetMaterialHandle()
{
    return reinterpret_cast<Multithreading::SynchSafePointer<Material> *>(&handle);
}

// From src/Rendering/0x00500DF0_Graphics_MaterialObject_AddTextureRequest.cpp
extern Eclipse::IGraphicsInternal *g_graphics;

extern ECBase::ECString g_defaultMissingTextureName;

void dao_emit_Map_VectorUA4f_ctor(Map<unsigned int, Math::VectorUA4f> *p, Math::VectorUA4f v);

typedef Map<unsigned int, ECBase::ECDynArray<Math::Float4> > VectorArrayDefaults;

template <> __declspec(noalias) TextureMap::Iterator TextureMap::Find(const unsigned int &);

// Find's body is visible here, as the original unit's template gave it (one
// folded out-of-line body for 4-byte keys and values, 0x004FF140): the caller
// keeps the found node in a register across the call only so.
template <class K, class V> typename Map<K, V>::Iterator Map<K, V>::Find(const K &key)
{
    Iterator result;
    typename Tree::iterator found(entries.find(key));
    const typename Tree::iterator end(entries.end());
    if (found != end)
    {
        result.valid = true;
        result.it = found;
    }
    return result;
}
