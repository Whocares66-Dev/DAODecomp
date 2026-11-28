#include <Graphics/IMemoryFootprint.h>
#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)
#include <map>
#include <string>
#include "ECBase/ECDynArray.h"
namespace Graphics
{
class IResourceVisitable;
}
#include <stdlib.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Multithreading
{
template <class T> struct SynchSafePointer
{
    T *ptr;
    int unk4;
};
} // namespace Multithreading

namespace Graphics
{
class Texture;
class MaterialParameterNames
{
  public:
    static MaterialParameterNames *Get();
    void *GetName(unsigned);
};
class MaterialObjectInstance
{
  public:
    void RemoveTextureParameter(void *);
    void SetTextureParameter(const void *, const void *);
    void RemoveVector4ArrayParameter(void *);
    void SetVector4ArrayParameter(void *, void *, bool);
    void RemoveVector4Parameter(void *);
    void SetParameter(void *, void *, int);
    void RemoveFloatParameter(void *);
    void SetFloatParameter(void *, float *, bool);
    void RemoveMatrixParameter(void *);
    void SetMatrixParameter(void *, const void *, bool);
};
} // namespace Graphics
namespace TexManager
{
class TextureManager
{
  public:
    static TextureManager *Get();
    const std::wstring &FindNameByTexture(const Multithreading::SynchSafePointer<Graphics::Texture> &);
};
} // namespace TexManager
namespace Core
{
template <class K, class V> class Map
{
  public:
    struct Iterator
    {
        typename std::map<K, V>::const_iterator it;
        bool valid;
    };
    __forceinline void Begin(Iterator &i) const
    {
        if (entries.size() == 0)
        {
            i.valid = false;
        }
        else
        {
            i.it = entries.begin();
            i.valid = true;
        }
    }
    __forceinline V &Value(const Iterator &i)
    {
        return i.valid ? const_cast<V &>(i.it->second) : defaultValue;
    }
    __forceinline void Next(Iterator &i) const
    {
        if (i.valid)
        {
            i.it._Inc();
            if (i.it == entries.end())
                i.valid = false;
        }
    }
    __forceinline K const &Key(const Iterator &i) const
    {
        return i.valid ? i.it->first : defaultKey;
    }
    std::map<K, V> entries;
    K defaultKey;
    V defaultValue;
};
} // namespace Core

namespace Graphics
{
class MaterialObject
{
  public:
    char pad0[0x78];
    Core::Map<unsigned, Multithreading::SynchSafePointer<Graphics::Texture> > textureDefaults;
    Core::Map<unsigned, ECBase::ECDynArray<Math::VectorUA4f> > vector4ArrayDefaults;
    Core::Map<unsigned, Math::VectorUA4f> vector4Defaults;
    Core::Map<unsigned, float> floatDefaults;
    char padE4[0x14];
    Core::Map<unsigned, void *> matrixDefaults;
};
} // namespace Graphics
namespace GraphicsStructures
{
class VertexElement;
namespace Morph
{
class NodeInfo : public Graphics::IMemoryFootprint
{
  public:
    virtual ~NodeInfo();
    virtual void GetMemoryFootprint(int *, int *);
    float translationX, translationY, translationZ;
    Graphics::IResourceVisitable *vertexStream;
    GraphicsStructures::VertexElement *vertexDeclaration;
    int vertexCount;
    bool hasVertexDeltas;
    Graphics::MaterialObject *material;
    void ApplyMaterialParams(Graphics::MaterialObjectInstance *, bool);
};
// FUNCTION: 0x005696E0
void NodeInfo::ApplyMaterialParams(Graphics::MaterialObjectInstance *instance, bool remove)
{
    if (!material || !instance)
        return;
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    {
        Core::Map<unsigned, Multithreading::SynchSafePointer<Graphics::Texture> > &m = material->textureDefaults;
        Core::Map<unsigned, Multithreading::SynchSafePointer<Graphics::Texture> >::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it))
        {
            void *name = names->GetName(m.Key(it));
            if (!remove && m.Value(it).ptr)
                instance->SetTextureParameter(name, &TexManager::TextureManager::Get()->FindNameByTexture(m.Value(it)));
            else
                instance->RemoveTextureParameter(name);
        }
    }
    {
        Core::Map<unsigned, ECBase::ECDynArray<Math::VectorUA4f> > &m = material->vector4ArrayDefaults;
        Core::Map<unsigned, ECBase::ECDynArray<Math::VectorUA4f> >::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it))
        {
            void *name = names->GetName(m.Key(it));
            if (remove)
                instance->RemoveVector4ArrayParameter(name);
            else
                instance->SetVector4ArrayParameter(name, &m.Value(it), false);
        }
    }
    {
        Core::Map<unsigned, Math::VectorUA4f> &m = material->vector4Defaults;
        Core::Map<unsigned, Math::VectorUA4f>::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it))
        {
            void *name = names->GetName(m.Key(it));
            if (remove)
                instance->RemoveVector4Parameter(name);
            else
                instance->SetParameter(name, &m.Value(it), false);
        }
    }
    {
        Core::Map<unsigned, float> &m = material->floatDefaults;
        Core::Map<unsigned, float>::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it))
        {
            void *name = names->GetName(m.Key(it));
            if (remove)
                instance->RemoveFloatParameter(name);
            else
                instance->SetFloatParameter(name, &m.Value(it), false);
        }
    }
    {
        Core::Map<unsigned, void *> &m = material->matrixDefaults;
        Core::Map<unsigned, void *>::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it))
        {
            void *name = names->GetName(m.Key(it));
            if (remove)
                instance->RemoveMatrixParameter(name);
            else
                instance->SetMatrixParameter(name, m.Value(it), false);
        }
    }
}
} // namespace Morph
} // namespace GraphicsStructures
