#include "Graphics/IMemoryFootprint.h"
#include "Math/VectorUA4f.h"                  // verified class header (tools/adopt.py)
#include "GraphicsStructures/VertexElement.h" // verified class header (tools/adopt.py)
#include <map>
#include <string>
#include <ios>
#include "Graphics/GraphicsDriver.h"
#include "Multithreading/SynchSafePointer.h"
namespace std
{
template <> basic_string<wchar_t>::basic_string(const basic_string<wchar_t> &);
}
void __cdecl _invalid_parameter_noinfo();
class WideStringStream : public virtual std::basic_ios<wchar_t, std::char_traits<wchar_t> >
{
  public:
    int pad0;
    std::wostream stream;
    WideStringStream *ResetWideStringStream(std::wstring);
};
struct Vector3
{
    float x, y, z;
    static Vector3 *Zero();
    static int Equals(const Vector3 *, const Vector3 *);
    static bool NotEquals(const Vector3 *, const Vector3 *);
};

namespace Graphics
{
class Texture;
class IResourceVisitable;
} // namespace Graphics
namespace std
{
template <class T> struct vector
{
    int proxy;
    T *first;
    T *last;
    T *end;
    unsigned size() const;
};

} // namespace std
namespace ECBase
{
template <class T> struct ECDynArray : std::vector<T>
{
    static T s_default;
    unsigned checkedSize() const
    {
        return this->first == 0 ? 0 : unsigned(this->last - this->first);
    }
    T &atOffset(unsigned i, unsigned offset) const
    {
        if (!(i < checkedSize()))
            _invalid_parameter_noinfo();
        return *(T *)((char *)this->first + offset);
    }
    __forceinline T &At(unsigned i, unsigned offset) const
    {
        if (i < checkedSize())
            return atOffset(i, offset);
        return s_default;
    }
};
} // namespace ECBase
template <class K, class V> struct Map
{
    typedef std::map<K, V> Tree;
    Tree map;
    K defaultKey;
    V defaultValue;
    __forceinline unsigned Size() const
    {
        return map.size();
    }
    struct Iterator
    {
        typename Tree::const_iterator current;
        bool valid;
    };
    __forceinline void Begin(Iterator &i) const
    {
        i.current = map.begin();
        i.valid = true;
    }
    __forceinline void Next(Iterator &i) const
    {
        if (i.valid)
        {
            i.current._Inc();
            if (!(i.current != map.end()))
                i.valid = false;
        }
    }
    __forceinline const K &Key(const Iterator &i) const
    {
        return i.valid ? i.current->first : defaultKey;
    }
    __forceinline const V &Value(const Iterator &i) const
    {
        return i.valid ? i.current->second : defaultValue;
    }
};
namespace Graphics
{
class MaterialObject
{
  public:
    int pad0[0x78 / 4];
    Map<unsigned, Multithreading::SynchSafePointer<Texture> > textureDefaults;
    Map<unsigned, ECBase::ECDynArray<Math::VectorUA4f> > vector4ArrayDefaults;
    Map<unsigned, Math::VectorUA4f> vector4Defaults;
    Map<unsigned, float> floatDefaults;
};
class MaterialParameterNames
{
  public:
    static MaterialParameterNames *Get();
    const std::wstring &GetName(unsigned);
};

} // namespace Graphics
namespace D3DDriver
{
class D3DGraphicsDriverManager
{
  public:
    virtual ~D3DGraphicsDriverManager();
    virtual void AcquireGraphicsDriver();
    virtual void ReleaseDriver();
    virtual void Initialize();
    virtual void Shutdown();
    virtual void vf14();
    virtual void DestroyDriver();
    virtual Graphics::GraphicsDriver *GetCurrentDriver();
    static D3DGraphicsDriverManager *Get();
};
} // namespace D3DDriver
namespace TexManager
{
class TextureManager
{
  public:
    static TextureManager *Get();
    const std::wstring &FindNameByTexture(const Multithreading::SynchSafePointer<Graphics::Texture> &);
};
} // namespace TexManager
namespace GraphicsStructures
{
unsigned __cdecl GetVertexStride(VertexElement *);
}
namespace GraphicsStructures
{
namespace Morph
{
class NodeInfo : public Graphics::IMemoryFootprint
{
  public:
    Vector3 translation;
    Graphics::IResourceVisitable *vertexStream;
    GraphicsStructures::VertexElement *vertexDeclaration;
    unsigned vertexCount;
    bool hasVertexDeltas;
    Graphics::MaterialObject *material;
    void WriteXML(WideStringStream *, const std::wstring &);
};
} // namespace Morph
} // namespace GraphicsStructures
static __forceinline WideStringStream *text(WideStringStream *s, const char *v)
{
    s->clear();
    std::operator<<(s->stream, v);
    return s;
}
static __forceinline void number(WideStringStream *s, float v)
{
    s->clear();
    s->stream << v;
}
static __forceinline WideStringStream *refNumber(WideStringStream *s, const float &v)
{
    number(s, v);
    return s;
}
namespace GraphicsStructures
{
namespace Morph
{
// FUNCTION: 0x0056B500
void NodeInfo::WriteXML(WideStringStream *stream, const std::wstring &name)
{
    if ((char)Vector3::Equals(&translation, Vector3::Zero()) == 0 || (vertexStream && hasVertexDeltas) || material)
    {
        text(text(stream, "<MeshHierarchy Name=\"")->ResetWideStringStream(name), "\">\n");
        if (Vector3::NotEquals(&translation, Vector3::Zero()))
        {
            text(stream, "<Translation>\n<![CDATA[");
            number(stream, translation.x);
            text(stream, " ");
            number(stream, translation.y);
            text(stream, " ");
            number(stream, translation.z);
            text(stream, " 1.0 ]]>\n</Translation>\n");
        }

        if (vertexStream && hasVertexDeltas)
        {
            for (GraphicsStructures::VertexElement *element = vertexDeclaration; element->stream != -1; ++element)
            {
                if (element->type == 3 && element->usage == 0 && element->usageIndex == 0)
                {
                    unsigned stride = GraphicsStructures::GetVertexStride(element);
                    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
                    char *data = (char *)driver->LockBuffer(vertexStream, 0, vertexCount * stride, 2);
                    if (data)
                    {
                        text(stream, "<Data Semantic=\"POSITION\" Type=\"Float4\" ElementCount=\"");
                        unsigned count = vertexCount;
                        stream->clear();
                        stream->stream << count;
                        text(stream, "\">\n<![CDATA[");
                        unsigned i = 0;
                        if (vertexCount > 0)
                        {
                            unsigned offset = 0;
                            do
                            {
                                const float *values = (const float *)(data + element->offset + offset);
                                for (int j = 0; j < 4; ++j)
                                {
                                    number(stream, values[j]);
                                    text(stream, " ");
                                }
                                text(stream, "\n");
                                offset += stride;
                                ++i;
                            } while (i < vertexCount);
                        }
                        text(stream, "]]>\n</Data>\n");
                        Graphics::GraphicsDriver *driver =
                            D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
                        driver->UnlockBuffer(vertexStream);
                    }
                    break;
                }
            }
        }
        if (material)
        {
            const Map<unsigned, ECBase::ECDynArray<Math::VectorUA4f> > &arrays = material->vector4ArrayDefaults;
            const Map<unsigned, Math::VectorUA4f> &vectors = material->vector4Defaults;
            const Map<unsigned, float> &floats = material->floatDefaults;
            const Map<unsigned, Multithreading::SynchSafePointer<Graphics::Texture> > &textures =
                material->textureDefaults;
            if (arrays.Size() || vectors.Size() || floats.Size() || textures.Size())
            {
                text(stream, "<MaterialObjectParameters>\n");

                {
                    Map<unsigned, Multithreading::SynchSafePointer<Graphics::Texture> >::Iterator it;

                    if (textures.Size())
                    {
                        for (textures.Begin(it); it.valid; textures.Next(it))
                        {
                            const std::wstring &key =
                                Graphics::MaterialParameterNames::Get()->GetName(textures.Key(it));
                            const std::wstring &resource =
                                TexManager::TextureManager::Get()->FindNameByTexture(textures.Value(it));
                            if (resource.length())
                            {
                                text(text(text(stream, "\t<texture Name=\"")->ResetWideStringStream(key),
                                          "\" ResName=\"")
                                         ->ResetWideStringStream(resource),
                                     "\" />\n");
                            }
                        }
                    }
                }
                {
                    Map<unsigned, ECBase::ECDynArray<Math::VectorUA4f> >::Iterator it;

                    if (arrays.Size())
                    {
                        for (arrays.Begin(it); it.valid; arrays.Next(it))
                        {
                            const std::wstring &key = Graphics::MaterialParameterNames::Get()->GetName(arrays.Key(it));
                            const ECBase::ECDynArray<Math::VectorUA4f> &value = arrays.Value(it);
                            text(text(stream, "\t<vector4farray Name=\"")->ResetWideStringStream(key), "\" value=\"");
                            unsigned i = 0;
                            if (value.size() > 0)
                            {
                                unsigned offset = 0;
                                do
                                {
                                    const Math::VectorUA4f &w = value.At(i, offset);
                                    const Math::VectorUA4f &z = value.At(i, offset);
                                    const Math::VectorUA4f &y = value.At(i, offset);
                                    const Math::VectorUA4f &x = value.At(i, offset);
                                    number(stream, x.x);
                                    text(stream, " ");
                                    number(stream, y.y);
                                    text(stream, " ");
                                    number(stream, z.z);
                                    text(stream, " ");
                                    number(stream, w.w);
                                    text(stream, " ");
                                    ++i;
                                    offset += 16;
                                } while (i < value.size());
                            }
                            text(stream, "\"/>\n");
                        }
                    }
                }
                {
                    Map<unsigned, Math::VectorUA4f>::Iterator it;

                    if (vectors.Size())
                    {
                        for (vectors.Begin(it); it.valid; vectors.Next(it))
                        {
                            const std::wstring &key = Graphics::MaterialParameterNames::Get()->GetName(vectors.Key(it));
                            const Math::VectorUA4f &value = vectors.Value(it);
                            text(text(stream, "\t<vector4f Name=\"")->ResetWideStringStream(key), "\" value=\"");
                            number(stream, value.x);
                            text(stream, " ");
                            number(stream, value.y);
                            text(stream, " ");
                            number(stream, value.z);
                            text(stream, " ");
                            number(stream, value.w);
                            text(stream, " ");
                            text(stream, "\"/>\n");
                        }
                    }
                }
                {
                    Map<unsigned, float>::Iterator it;

                    if (floats.Size())
                    {
                        for (floats.Begin(it); it.valid; floats.Next(it))
                        {
                            const std::wstring &key = Graphics::MaterialParameterNames::Get()->GetName(floats.Key(it));
                            const float &value = floats.Value(it);
                            text(refNumber(
                                     text(text(stream, "\t<float Name=\"")->ResetWideStringStream(key), "\" value=\""),
                                     value),
                                 "\" />\n");
                        }
                    }
                }
                text(stream, "</MaterialObjectParameters>\n");
            }
        }
        text(stream, "</MeshHierarchy>\n");
    }
}
} // namespace Morph
} // namespace GraphicsStructures
