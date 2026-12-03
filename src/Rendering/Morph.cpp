// The original translation unit of the object 0x00569090..0x00571520 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Keep this expression at x87 precision until the result is passed to SetLod.
#define SPEEDTREE_LOD_MAX(value, low) ((value) > (low) ? (value) : (low))
#define SPEEDTREE_LOD_MIN(value, high) ((value) < (high) ? (value) : (high))
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Math/Float4.h"

typedef ECBase::ECDynArray<Math::Float4> VectorParameterArray;

// These container operations are called out of line in the morph writer.
template __declspec(noinline) __declspec(nothrow) void std::vector<float *>::_Tidy();

template __declspec(noinline) __declspec(nothrow) void std::vector<unsigned>::_Tidy();

template __declspec(noinline) std::vector<ECBase::ECString>::~vector();

template __declspec(noinline) __declspec(nothrow) void std::vector<VectorParameterArray *>::_Tidy();

template __declspec(noinline) __declspec(nothrow) void std::vector<Math::Float4>::_Tidy();

template __declspec(noinline) std::vector<Math::Float4>::size_type std::vector<Math::Float4>::size() const;

template __forceinline ECBase::ECDynArray<float *>::~ECDynArray();

template __forceinline ECBase::ECDynArray<unsigned>::~ECDynArray();

template __forceinline ECBase::ECDynArray<ECBase::ECString>::~ECDynArray();

template __forceinline ECBase::ECDynArray<VectorParameterArray *>::~ECDynArray();

template __forceinline ECBase::ECDynArray<Math::Float4>::~ECDynArray();

#include "GraphicsStructures/Morph.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "ECMemory/ECMemory.h"
#include "Gff4/Field.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialObject.h"
#include "WideStringStream.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialParameterNames.h"
#include "TexManager/TextureManager.h"

typedef GraphicsStructures::Morph::TargetMap::Map MorphTargetTable;

// The hash reset expands the VC8 bucket assignment into erase and insert.
template <>
__forceinline void MorphTargetTable::_Myvec::assign(MorphTargetTable::_Myvec::size_type count,
                                                    const MorphTargetTable::_Myvec::value_type &value)
{
    value_type copy = value;
    iterator last = end();
    iterator first = begin();
    erase(first, last);
    insert(begin(), count, copy);
}

template __forceinline void MorphTargetTable::_Mybase::clear();

// The GFF4 templates call the vector cleanup directly.
template __declspec(noinline) __declspec(nothrow) void std::vector<Gff4::Field>::_Tidy();

template <> __forceinline ECBase::ECDynArray<Gff4::Field>::~ECDynArray()
{
}

#include "GraphicsStructures/VertexElement.h"
#include "Gff4/FlatFile.h"
#include "Gff4/FlatRef.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Gff4/FlatListRef.h"
#include "Math/Point4f.h"
#include "Math/VectorUA4f.h"
#include "dao_vc8_intrin.h"
#include <xmmintrin.h>
#include <math.h>
#include "SpeedTree.h"
#include "Graphics/Batch.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "GraphicsStructures/SpeedTreeModel.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "Graphics/ISceneInstance.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/LightSlot.h"
#include "Math/Matrix4x4f.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "Graphics/MaterialObjectManager.h"
#include "Renderer/VertexStreamList.h"
#include "String/String.h"
#include "GraphicsStructures/BillboardVertex.h"

// The forest destructor inlines the array destructor and calls vector::_Tidy.
template __declspec(noinline) __declspec(nothrow) void std::vector<
    GraphicsStructures::SpeedTreeForest::ModelGroup *>::_Tidy();

template <> __forceinline ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::~ECDynArray()
{
}

// The exe calls these out of line (empty 0x0086BEE0, folded across pointer
// element types).
template __declspec(noinline) bool std::vector<GraphicsStructures::SpeedTreeInstance *>::empty() const;

extern Eclipse::IGraphicsInternal *g_graphics;

extern float g_cutoffFade;

extern ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance *> g_fadedTreeInstances;

namespace
{
__forceinline int GetLightKind(GraphicsStructures::ILight *light)
{
    typedef int(__thiscall * LightKind)(GraphicsStructures::ILight *);
    return (*reinterpret_cast<LightKind **>(light))[4](light);
}

template <class T> __forceinline T *GetData(ECBase::ECDynArray<T> &a)
{
    return a.size() ? &*a.begin() : 0;
}

} // namespace

extern Math::Vector4f g_speedTreeCameraPosition;

extern Renderer::ICameraInternal *g_speedTreeCamera;

extern unsigned char g_captureMovie;

extern bool g_inUmbraDepthPass;

extern unsigned char g_depthPassColorWrite;

extern bool g_shadowPartitionActive;

namespace GraphicsStructures
{
// FUNCTION: 0x00569090
ECBase::ECDynArray<Math::Float4> *Morph::NodeInfo::FindVector4ArrayParameter(void *name)
{
    if (!material)
        return 0;
    return material->FindVector4ArrayParameter(name);
}

// FUNCTION: 0x005690B0
void Morph::NodeInfo::GetMemoryFootprint(int *main, int *other)
{
    int *bytes = main;
    if (vertexStream)
    {
        Graphics::VertexRenderStream *stream = static_cast<Graphics::VertexRenderStream *volatile &>(vertexStream);
        // IMemoryFootprint follows the Token base in a vertex stream.
        __assume(stream != 0);
        Graphics::IMemoryFootprint *footprint = static_cast<Graphics::IMemoryFootprint *>(stream);
        footprint->GetMemoryFootprint(bytes, other);
    }
    else
    {
        *bytes = 0;
        *other = 0;
    }
    *bytes += (vertexDeclaration ? 0x18 : 0) + 0x24;
}

// FUNCTION: 0x00569110
void Morph::NodeInfo::VisitResources(void *visitor)
{
    if (vertexStream)
    {
        static_cast<D3DDriver::D3DVertexStream *>(vertexStream)
            ->CollectResourceFootprint(static_cast<Graphics::MemoryFootprintTally *>(visitor));
    }
}

} // namespace GraphicsStructures

// A hash-map insertion copies the material name and the node into one map entry.
// FUNCTION: 0x005694B0 std::pair<ECBase::ECString,GraphicsStructures::Morph::NodeInfo>::pair
template std::pair<const ECBase::ECString, GraphicsStructures::Morph::NodeInfo>::pair(
    const std::pair<ECBase::ECString, GraphicsStructures::Morph::NodeInfo> &);

namespace GraphicsStructures
{
// FUNCTION: 0x00569500
void Morph::NodeInfo::Release(void *manager)
{
    if (vertexDeclaration)
    {
        ECMemory::Free(vertexDeclaration);
        vertexDeclaration = 0;
    }
    if (vertexStream && manager)
    {
        Graphics::GetSubmitDriver()->DestroyStream(vertexStream);
        vertexStream = 0;
    }
    if (material)
    {
        delete material;
        material = 0;
    }
    translation.z = translation.y = translation.x = 0.0f;
    static_cast<Graphics::VertexRenderStream *volatile &>(vertexStream) = 0;
    static_cast<VertexElement *volatile &>(vertexDeclaration) = 0;
    static_cast<volatile unsigned int &>(vertexCount) = 0;
    static_cast<Graphics::MaterialObject *volatile &>(material) = 0;
    static_cast<volatile bool &>(hasVertexDeltas) = true;
}

// FUNCTION: 0x00569680
void Morph::VisitResources(void *visitor)
{
    NodeMap::Cursor pos = nodes.First();
    while (pos.second)
    {
        nodes.GetValue(pos).VisitResources(visitor);
        nodes.Next(pos);
    }
}

typedef Graphics::TextureParameterMap TextureParameterMap;

typedef Multithreading::SynchSafePointer<int> StoredTextureHandle;

typedef TexManager::TextureManager::TexturePtr TexturePtr;

typedef std::map<unsigned int, StoredTextureHandle> TextureTree;

struct TextureParameterIterator
{
    TextureTree::const_iterator current;
    bool valid;
};

static __forceinline void BeginTextureParameters(const TextureParameterMap &map, TextureParameterIterator &it)
{
    if (map.size() == 0)
        it.valid = false;
    else
    {
        it.current = map.begin();
        it.valid = true;
    }
}

static __forceinline void NextTextureParameter(const TextureParameterMap &map, TextureParameterIterator &it)
{
    if (it.valid)
    {
        ++it.current;
        if (it.current == map.end())
            it.valid = false;
    }
}

static __forceinline const unsigned int &TextureParameterKey(const TextureParameterMap &map,
                                                             const TextureParameterIterator &it)
{
    return it.valid ? it.current->first : map.defaultKey;
}

static __forceinline const TexturePtr &TextureParameterValue(const TextureParameterMap &map,
                                                             const TextureParameterIterator &it)
{
    const StoredTextureHandle &handle = it.valid ? it.current->second : map.defaultValue.ptr;
    return reinterpret_cast<const TexturePtr &>(handle);
}

// FUNCTION: 0x005696E0
void Morph::NodeInfo::ApplyMaterialParams(void *materialInstance, bool remove)
{
    Graphics::MaterialObjectInstance *instance = static_cast<Graphics::MaterialObjectInstance *>(materialInstance);
    if (!material || !instance)
        return;
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    {
        const TextureParameterMap &m = material->textureDefaults;
        TextureParameterIterator it;
        for (BeginTextureParameters(m, it); it.valid; NextTextureParameter(m, it))
        {
            void *name = names->GetName(TextureParameterKey(m, it));
            if (!remove && TextureParameterValue(m, it).target)
                instance->SetTextureParameter(
                    *static_cast<const ECBase::ECString *>(name),
                    TexManager::TextureManager::Get()->FindNameByTexture(TextureParameterValue(m, it)));
            else
                instance->RemoveTextureParameter(name);
        }
    }
    {
        Map<unsigned, ECBase::ECDynArray<Math::Float4> > &m = material->vector4ArrayDefaults;
        Map<unsigned, ECBase::ECDynArray<Math::Float4> >::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it))
        {
            void *name = names->GetName(m.Key(it));
            if (remove)
                instance->RemoveVector4ArrayParameter(name);
            else
                instance->SetVector4ArrayParameter(name, const_cast<ECBase::ECDynArray<Math::Float4> *>(&m.Value(it)),
                                                   false);
        }
    }
    {
        Map<unsigned, Math::Float4> &m = material->vector4Defaults;
        Map<unsigned, Math::Float4>::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it))
        {
            void *name = names->GetName(m.Key(it));
            if (remove)
                instance->RemoveVector4Parameter(name);
            else
                instance->SetParameter(name, const_cast<Math::Float4 *>(&m.Value(it)), false);
        }
    }
    {
        Map<unsigned, float> &m = material->floatDefaults;
        Map<unsigned, float>::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it))
        {
            void *name = names->GetName(m.Key(it));
            if (remove)
                instance->RemoveFloatParameter(name);
            else
                instance->SetFloatParameter(name, const_cast<float *>(&m.Value(it)), false);
        }
    }
    {
        Map<unsigned, void *> &m = material->matrixDefaults;
        Map<unsigned, void *>::Iterator it;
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

} // namespace GraphicsStructures

// FUNCTION: 0x00569CD0
void GraphicsStructures::Morph::GetMemoryFootprint(int *main, int *other)
{
    *main = 0;
    *other = 0;
    *main += GetListByteSize() + sizeof(Morph);
    *main += name.size() * 2;
    int own = 0, shared = 0;
    NodeMap::Cursor pos = nodes.First();
    while (pos.second)
    {
        nodes.GetValue(pos).GetMemoryFootprint(&own, &shared);
        *main += own + (pos.second ? pos.first->first : nodes.name).size() * 2;
        *other += shared;
        nodes.Next(pos);
    }
    unsigned count = partNames.InlineSize();
    for (unsigned i = 0; i < count; ++i)
        *main += partNames[i].size() * 2;
    count = tintFileNames.InlineSize();
    for (unsigned i = 0; i < count; ++i)
        *main += tintFileNames[i].size() * 2;
}

typedef StringMap<GraphicsStructures::Morph::NodeInfo, ECBase::ECString>::Map MorphNodeTable;

template __declspec(noinline) MorphNodeTable::hash_map(const key_compare &traits, const allocator_type &alloc);

// FUNCTION: 0x0056B040
template <>
StringMap<GraphicsStructures::Morph::NodeInfo, ECBase::ECString>::StringMap(GraphicsStructures::Morph::NodeInfo value)
    : map(MorphNodeTable::key_compare(), MorphNodeTable::allocator_type()), defaultValue(value)
{
}

namespace Gff4
{
static __forceinline void *FindField(FlatRef &ref, unsigned id)
{
    TemplateView view;
    return ref.GetTemplateView(&view)->FindFieldById(id);
}

static __forceinline unsigned AllocateList(FlatRef &ref, const unsigned &index, unsigned count)
{
    FlatFile *file = ref.file;
    return file->AllocStructArray(index, count, 0);
}

static __forceinline FlatListRef *GetList(FlatRef &ref, FlatListRef &out, unsigned offset)
{
    FlatFile *file = ref.file;
    return file->GetOffsetFirstRefAt(&out, offset);
}

static __forceinline void SetStringOffset(FlatRef &ref, void *field, const wchar_t *value)
{
    if (field)
        ref.SetOffsetField(field, ref.file->AddString(&value));
}

static __forceinline void StringField(FlatRef &ref, unsigned id, const ECBase::ECString &text)
{
    TemplateView view;
    void *field = ref.GetTemplateView(&view)->FindFieldById(id);
    SetStringOffset(ref, field, text.c_str());
}

} // namespace Gff4

namespace GraphicsStructures
{
static __forceinline void AddVectorParameter(ECBase::ECDynArray<ECBase::ECString> &names,
                                             ECBase::ECDynArray<VectorParameterArray *> &arrays,
                                             const ECBase::ECString &name, VectorParameterArray *values,
                                             const Math::Float4 &value)
{
    values->push_back(value);
    names.push_back(name);
    arrays.push_back(values);
}

static __forceinline bool AddArrayParameter(ECBase::ECDynArray<ECBase::ECString> &names,
                                            ECBase::ECDynArray<VectorParameterArray *> &arrays,
                                            const ECBase::ECString &name, VectorParameterArray *values)
{
    if (!values)
        return false;
    names.push_back(name);
    arrays.push_back(values);
    return true;
}

unsigned int GetVertexStride(VertexElement *);

template <class MapT> struct ConstMapIter
{
    typename MapT::Tree::const_iterator current;
    bool valid;
};

template <class MapT> static __forceinline void BeginConstMap(const MapT &m, ConstMapIter<MapT> &i)
{
    i.current = m.entries.begin();
    i.valid = true;
}

template <class MapT> static __forceinline void NextConstMap(const MapT &m, ConstMapIter<MapT> &i)
{
    if (i.valid)
    {
        ++i.current;
        if (!(i.current != m.entries.end()))
            i.valid = false;
    }
}

template <class MapT>
static __forceinline const typename MapT::Tree::key_type &KeyConstMap(const MapT &m, const ConstMapIter<MapT> &i)
{
    return i.valid ? i.current->first : m.key;
}

template <class MapT>
static __forceinline const typename MapT::Tree::mapped_type &ValueConstMap(const MapT &m, const ConstMapIter<MapT> &i)
{
    return i.valid ? i.current->second : m.defaultValue;
}

struct Float4ArrayView : VectorParameterArray
{
    const Math::Float4 &CheckedAtOffset(unsigned int index, unsigned int byteOffset) const
    {
        if (!(index < InlineSize()))
            _invalid_parameter_noinfo();
        return *reinterpret_cast<const Math::Float4 *>(reinterpret_cast<const char *>(this->_Myfirst) + byteOffset);
    }
    __forceinline const Math::Float4 &AtByteOffset(unsigned int index, unsigned int byteOffset) const
    {
        if (index < InlineSize())
            return CheckedAtOffset(index, byteOffset);
        return s_default;
    }
};

struct XmlTextureParameterIterator
{
    TextureTree::const_iterator current;
    bool valid;
};

static __forceinline void BeginXmlTextureParameters(const TextureParameterMap &map, XmlTextureParameterIterator &it)
{
    it.current = map.begin();
    it.valid = true;
}

static __forceinline void NextXmlTextureParameter(const TextureParameterMap &map, XmlTextureParameterIterator &it)
{
    if (it.valid)
    {
        ++it.current;
        if (!(it.current != map.end()))
            it.valid = false;
    }
}

static __forceinline const unsigned int &XmlTextureParameterKey(const TextureParameterMap &map,
                                                                const XmlTextureParameterIterator &it)
{
    return it.valid ? it.current->first : map.defaultKey;
}

static __forceinline const TexturePtr &XmlTextureParameterValue(const TextureParameterMap &map,
                                                                const XmlTextureParameterIterator &it)
{
    const StoredTextureHandle &handle = it.valid ? it.current->second : map.defaultValue.ptr;
    return reinterpret_cast<const TexturePtr &>(handle);
}

static __forceinline WideStringStream *WriteMorphXmlText(WideStringStream *s, const char *v)
{
    s->stream.clear();
    std::operator<<(s->stream, v);
    return s;
}

static __forceinline void WriteMorphXmlFloat(WideStringStream *s, float v)
{
    s->stream.clear();
    s->stream << v;
}

static __forceinline WideStringStream *WriteMorphXmlFloatRef(WideStringStream *s, const float &v)
{
    WriteMorphXmlFloat(s, v);
    return s;
}

// FUNCTION: 0x0056B500
void Morph::NodeInfo::WriteXML(WideStringStream *stream, const ECBase::ECString &name)
{
    if (!Vector3::Equals(&translation, &Vector3::Zero()) || (vertexStream && hasVertexDeltas) || material)
    {
        WriteMorphXmlText(WriteMorphXmlText(stream, "<MeshHierarchy Name=\"")->ResetWideStringStream(name), "\">\n");
        if (Vector3::NotEquals(&translation, &Vector3::Zero()))
        {
            WriteMorphXmlText(stream, "<Translation>\n<![CDATA[");
            WriteMorphXmlFloat(stream, translation.x);
            WriteMorphXmlText(stream, " ");
            WriteMorphXmlFloat(stream, translation.y);
            WriteMorphXmlText(stream, " ");
            WriteMorphXmlFloat(stream, translation.z);
            WriteMorphXmlText(stream, " 1.0 ]]>\n</Translation>\n");
        }

        if (vertexStream && hasVertexDeltas)
        {
            for (VertexElement *element = vertexDeclaration; element->stream != -1; ++element)
            {
                if (element->type == 3 && element->usage == 0 && element->usageIndex == 0)
                {
                    unsigned int stride = GetVertexStride(element);
                    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
                    char *data = static_cast<char *>(driver->LockBuffer(vertexStream, 0, vertexCount * stride, 2));
                    if (data)
                    {
                        WriteMorphXmlText(stream, "<Data Semantic=\"POSITION\" Type=\"Float4\" ElementCount=\"");
                        unsigned int count = vertexCount;
                        stream->stream.clear();
                        stream->stream << count;
                        WriteMorphXmlText(stream, "\">\n<![CDATA[");
                        for (unsigned int i = 0; i < vertexCount; ++i)
                        {
                            const float *values = reinterpret_cast<const float *>(data + element->offset + i * stride);
                            for (int j = 0; j < 4; ++j)
                            {
                                WriteMorphXmlFloat(stream, values[j]);
                                WriteMorphXmlText(stream, " ");
                            }
                            WriteMorphXmlText(stream, "\n");
                        }
                        WriteMorphXmlText(stream, "]]>\n</Data>\n");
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
            const Map<unsigned int, VectorParameterArray> &arrays = material->vector4ArrayDefaults;
            const Map<unsigned int, Math::Float4> &vectors = material->vector4Defaults;
            const Map<unsigned int, float> &floats = material->floatDefaults;
            const TextureParameterMap &textures = material->textureDefaults;
            if (arrays.entries.size() || vectors.entries.size() || floats.entries.size() || textures.size())
            {
                WriteMorphXmlText(stream, "<MaterialObjectParameters>\n");

                {
                    XmlTextureParameterIterator it;
                    if (textures.size())
                        for (BeginXmlTextureParameters(textures, it); it.valid; NextXmlTextureParameter(textures, it))
                        {
                            const ECBase::ECString &key = *static_cast<const ECBase::ECString *>(
                                Graphics::MaterialParameterNames::Get()->GetName(XmlTextureParameterKey(textures, it)));
                            const ECBase::ECString &resource = TexManager::TextureManager::Get()->FindNameByTexture(
                                XmlTextureParameterValue(textures, it));
                            if (resource.length())
                            {
                                WriteMorphXmlText(
                                    WriteMorphXmlText(
                                        WriteMorphXmlText(stream, "\t<texture Name=\"")->ResetWideStringStream(key),
                                        "\" ResName=\"")
                                        ->ResetWideStringStream(resource),
                                    "\" />\n");
                            }
                        }
                }
                {
                    ConstMapIter<Map<unsigned int, VectorParameterArray> > it;
                    if (arrays.entries.size())
                        for (BeginConstMap(arrays, it); it.valid; NextConstMap(arrays, it))
                        {
                            const ECBase::ECString &key = *static_cast<const ECBase::ECString *>(
                                Graphics::MaterialParameterNames::Get()->GetName(KeyConstMap(arrays, it)));
                            VectorParameterArray &value = const_cast<VectorParameterArray &>(ValueConstMap(arrays, it));
                            WriteMorphXmlText(
                                WriteMorphXmlText(stream, "\t<vector4farray Name=\"")->ResetWideStringStream(key),
                                "\" value=\"");
                            unsigned int i = 0;
                            if (value.size() > 0)
                            {
                                unsigned int byteOffset = 0;
                                do
                                {
                                    const Math::Float4 &elemW =
                                        static_cast<const Float4ArrayView &>(value).AtByteOffset(i, byteOffset);
                                    const Math::Float4 &elemZ =
                                        static_cast<const Float4ArrayView &>(value).AtByteOffset(i, byteOffset);
                                    const Math::Float4 &elemY =
                                        static_cast<const Float4ArrayView &>(value).AtByteOffset(i, byteOffset);
                                    const Math::Float4 &elemX =
                                        static_cast<const Float4ArrayView &>(value).AtByteOffset(i, byteOffset);
                                    WriteMorphXmlFloat(stream, elemX.x);
                                    WriteMorphXmlText(stream, " ");
                                    WriteMorphXmlFloat(stream, elemY.y);
                                    WriteMorphXmlText(stream, " ");
                                    WriteMorphXmlFloat(stream, elemZ.z);
                                    WriteMorphXmlText(stream, " ");
                                    WriteMorphXmlFloat(stream, elemW.w);
                                    WriteMorphXmlText(stream, " ");
                                    ++i;
                                    byteOffset += sizeof(Math::Float4);
                                } while (i < value.size());
                            }
                            WriteMorphXmlText(stream, "\"/>\n");
                        }
                }
                {
                    ConstMapIter<Map<unsigned int, Math::Float4> > it;
                    if (vectors.entries.size())
                        for (BeginConstMap(vectors, it); it.valid; NextConstMap(vectors, it))
                        {
                            const ECBase::ECString &key = *static_cast<const ECBase::ECString *>(
                                Graphics::MaterialParameterNames::Get()->GetName(KeyConstMap(vectors, it)));
                            const Math::Float4 &value = ValueConstMap(vectors, it);
                            WriteMorphXmlText(
                                WriteMorphXmlText(stream, "\t<vector4f Name=\"")->ResetWideStringStream(key),
                                "\" value=\"");
                            WriteMorphXmlFloat(stream, value.x);
                            WriteMorphXmlText(stream, " ");
                            WriteMorphXmlFloat(stream, value.y);
                            WriteMorphXmlText(stream, " ");
                            WriteMorphXmlFloat(stream, value.z);
                            WriteMorphXmlText(stream, " ");
                            WriteMorphXmlFloat(stream, value.w);
                            WriteMorphXmlText(stream, " ");
                            WriteMorphXmlText(stream, "\"/>\n");
                        }
                }
                {
                    ConstMapIter<Map<unsigned int, float> > it;
                    if (floats.entries.size())
                        for (BeginConstMap(floats, it); it.valid; NextConstMap(floats, it))
                        {
                            const ECBase::ECString &key = *static_cast<const ECBase::ECString *>(
                                Graphics::MaterialParameterNames::Get()->GetName(KeyConstMap(floats, it)));
                            const float &value = ValueConstMap(floats, it);
                            WriteMorphXmlText(
                                WriteMorphXmlFloatRef(
                                    WriteMorphXmlText(
                                        WriteMorphXmlText(stream, "\t<float Name=\"")->ResetWideStringStream(key),
                                        "\" value=\""),
                                    value),
                                "\" />\n");
                        }
                }
                WriteMorphXmlText(stream, "</MaterialObjectParameters>\n");
            }
        }
        WriteMorphXmlText(stream, "</MeshHierarchy>\n");
    }
}

// FUNCTION: 0x0056C6F0
bool Morph::WriteXML(WideStringStream &stream)
{
    if (name.empty())
    {
        return false;
    }

    stream << "<?xml version=\"1.0\" ?>\n";
    *(stream << "<Morph Name=\"").ResetWideStringStream(name) << ".mor.xml\">\n";

    for (unsigned int i = 0; i < partNames.InlineSize(); ++i)
    {
        *(stream << "<Part Name=\"").ResetWideStringStream(partNames[i]) << "\"/>\n";
    }
    for (unsigned int i = 0; i < tintFileNames.InlineSize(); ++i)
    {
        *(stream << "<TintFile Name=\"").ResetWideStringStream(tintFileNames[i]) << "\"/>\n";
    }

    NodeMap::Cursor pos;
    for (nodes.Begin(pos); pos.second; nodes.Next(pos))
    {
        const ECBase::ECString &key = pos.second ? pos.first->first : nodes.name;
        nodes.GetValue(pos).WriteXML(&stream, key);
    }

    stream << "</Morph>\n";
    return true;
}

// FUNCTION: 0x0056CEF0
void Morph::NodeInfo::Write(Gff4::FlatRef *ref, const ECBase::ECString &name, const NodeTemplates &templates)
{
    ref->SetStringField(2, const_cast<ECBase::ECString *>(&name));
    // SetVector4Field copies 16 aligned bytes. CopyXYZ writes only x, y and z.
    Math::Vector4f position;
    reinterpret_cast<Vector3 *>(&position)->CopyXYZ(&translation);
    {
        Gff4::TemplateView view;
        ref->SetVector4Field(ref->GetTemplateView(&view)->FindFieldById(4), &position.x);
        ref->SetDwordField(ref->GetTemplateView(&view)->FindFieldById(0x1f4d), 0u);
        if (vertexStream && hasVertexDeltas)
        {
            VertexElement *element = vertexDeclaration;
            while (element->stream != -1)
            {
                if (element->type == 3 && element->usage == 0 && element->usageIndex == 0)
                {
                    unsigned int stride = GetVertexStride(element);
                    void *data = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->LockBuffer(
                        vertexStream, 0, vertexCount * stride, 2);
                    if (data)
                    {
                        unsigned int offset = ref->file->AppendArray(vertexCount * stride / 4, data);
                        ref->SetOffsetField(ref->GetTemplateView(&view)->FindFieldById(0x1f58), offset);
                        ref->SetDwordField(ref->GetTemplateView(&view)->FindFieldById(0x1f4d), &vertexCount);
                        D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->UnlockBuffer(vertexStream);
                    }
                    break;
                }
                ++element;
            }
        }
    }
    if (!material)
        return;
    const Map<unsigned, float> &floats = material->floatDefaults;
    const Map<unsigned, Math::Float4> &vectors = material->vector4Defaults;
    const Map<unsigned, VectorParameterArray> &arrays = material->vector4ArrayDefaults;
    const Graphics::TextureParameterMap &textures = material->textureDefaults;
    if (!floats.entries.size() && !arrays.entries.size() && !vectors.entries.size() && !textures.size())
        return;
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    ECBase::ECDynArray<float *> floatValues(0);
    ECBase::ECDynArray<ECBase::ECString> floatNames(0);
    ECBase::ECDynArray<VectorParameterArray *> vectorValues(0);
    ECBase::ECDynArray<ECBase::ECString> vectorNames(0);
    ECBase::ECDynArray<ECBase::ECString> textureValues(0);
    ECBase::ECDynArray<ECBase::ECString> textureNames(0);
    ECBase::ECDynArray<unsigned> ownsVectorArray(0);
    float *floatValue;
    {
        Map<unsigned, float>::Iterator it;
        floats.Begin(it);
        while (it.valid)
        {
            ECBase::ECString parameterName(*static_cast<const ECBase::ECString *>(names->GetName(floats.Key(it))));
            floatValue = material->FindFloatParameter(&parameterName);
            if (floatValue)
            {
                floatNames.push_back(parameterName);
                floatValues.push_back(floatValue);
            }
            floats.Next(it);
        }
    }
    {
        Map<unsigned, Math::Float4>::Iterator it;
        vectors.Begin(it);
        while (it.valid)
        {
            ECBase::ECString parameterName(*static_cast<const ECBase::ECString *>(names->GetName(vectors.Key(it))));
            Math::Float4 *value = static_cast<Math::Float4 *>(material->FindVector4Parameter(&parameterName));
            if (value)
            {
                // A single vector uses the same list format as an array parameter.
                AddVectorParameter(vectorNames, vectorValues, parameterName, new VectorParameterArray(0), *value);
                ownsVectorArray.push_back(1u);
            }
            vectors.Next(it);
        }
    }
    {
        Map<unsigned, VectorParameterArray>::Iterator it;
        arrays.Begin(it);
        while (it.valid)
        {
            ECBase::ECString parameterName(*static_cast<const ECBase::ECString *>(names->GetName(arrays.Key(it))));
            VectorParameterArray *values = material->FindVector4ArrayParameter(&parameterName);
            if (AddArrayParameter(vectorNames, vectorValues, parameterName, values))
                ownsVectorArray.push_back(0u);
            arrays.Next(it);
        }
    }
    {
        TextureParameterIterator it;
        BeginTextureParameters(textures, it);
        while (it.valid)
        {
            ECBase::ECString parameterName(
                *static_cast<const ECBase::ECString *>(names->GetName(TextureParameterKey(textures, it))));
            const Multithreading::SynchSafePointer<Graphics::Texture> &value =
                material->GetTextureParameter(&parameterName);
            if (value.target)
            {
                const ECBase::ECString &resourceName = TexManager::TextureManager::Get()->FindNameByTexture(value);
                if (resourceName.GetLength())
                {
                    textureNames.push_back(parameterName);
                    textureValues.push_back(resourceName);
                }
            }
            NextTextureParameter(textures, it);
        }
    }
    unsigned offset = AllocateList(*ref, templates.factor, floatValues.size());
    ref->SetOffsetField(FindField(*ref, 0x59de), offset);
    Gff4::FlatListRef list;
    GetList(*ref, list, offset);
    for (unsigned i = 0; i < floatValues.size(); ++i)
    {
        Gff4::FlatRef item;
        Gff4::TemplateView view;
        list.GetElement(item, i, view);
        StringField(item, 2, floatNames[i]);
        float *factor = floatValues[i];
        item.SetFloatField(FindField(item, 0x59df), factor);
    }
    offset = AllocateList(*ref, templates.position, textureValues.size());
    ref->SetOffsetField(FindField(*ref, 0x59dc), offset);
    {
        Gff4::FlatListRef temp;
        list = *GetList(*ref, temp, offset);
    }
    for (unsigned i = 0; i < textureValues.size(); ++i)
    {
        Gff4::FlatRef item;
        Gff4::TemplateView view;
        list.GetElement(item, i, view);
        StringField(item, 2, textureNames[i]);
        StringField(item, 0x59db, textureValues[i]);
    }
    offset = AllocateList(*ref, templates.vector, vectorValues.size());
    ref->SetOffsetField(FindField(*ref, 0x59dd), offset);
    {
        Gff4::FlatListRef temp;
        list = *GetList(*ref, temp, offset);
    }
    for (unsigned i = 0; i < vectorValues.size(); ++i)
    {
        Gff4::FlatRef item;
        Gff4::TemplateView view;
        list.GetElement(item, i, view);
        StringField(item, 2, vectorNames[i]);
        Math::Point4f *buffer = new Math::Point4f[vectorValues[i]->InlineSize()];
        for (unsigned j = 0; j < vectorValues[i]->InlineSize(); ++j)
        {
            const Math::VectorUA4f value(&(*vectorValues[i])[j]);
            buffer[j].x = value.x;
            buffer[j].y = value.y;
            buffer[j].z = value.z;
            buffer[j].w = value.w;
        }
        unsigned blob = item.file->AddBlob16(vectorValues[i]->InlineSize(), buffer);
        item.SetOffsetField(FindField(item, 0x11), blob);
        delete[] buffer;
    }
    for (unsigned i = 0; i < ownsVectorArray.size(); ++i)
    {
        if (ownsVectorArray[i])
        {
            delete vectorValues[i];
            vectorValues[i] = 0;
        }
    }
}

// FUNCTION: 0x0056EC40
Morph::~Morph()
{
    if (manager)
    {
        NodeMap::Cursor pos = nodes.First();
        while (pos.second)
        {
            nodes.GetValue(pos).Release(manager);
            nodes.Next(pos);
        }
    }
    partNames.Clear(false);
    tintFileNames.Clear(false);
    targets.map.clear();
}

static __forceinline void AddNodeField(Gff4::Template &node, unsigned int id, unsigned int type)
{
    node.AddField(id, Gff4::FieldType(type));
}

// FUNCTION: 0x0056F1B0
Morph::NodeTemplates Morph::AddNodeTemplates(Gff4::FlatFile *flatFile)
{
    Gff4::Template position(0x6d727074);
    AddNodeField(position, 2, 0xe);
    AddNodeField(position, 0x59db, 0xe);
    unsigned int positionIndex = flatFile->AddAlignedTemplate(&position);

    Gff4::Template vector(0x6d727076);
    AddNodeField(vector, 2, 0xe);
    AddNodeField(vector, 0x11, 0x8000000c);
    unsigned int vectorIndex = flatFile->AddAlignedTemplate(&vector);

    Gff4::Template factor(0x6d727066);
    AddNodeField(factor, 2, 0xe);
    AddNodeField(factor, 0x59df, 8);
    unsigned int factorIndex = flatFile->AddAlignedTemplate(&factor);

    Gff4::Template node(0x65646f6e);
    AddNodeField(node, 2, 0xe);
    AddNodeField(node, 4, 10);
    AddNodeField(node, 0x1f58, 0x80000008);
    AddNodeField(node, 0x1f4d, 4);
    AddNodeField(node, 0x59dc, positionIndex | 0xc0000000);
    AddNodeField(node, 0x59dd, vectorIndex | 0xc0000000);
    AddNodeField(node, 0x59de, factorIndex | 0xc0000000);

    NodeTemplates result;
    result.node = flatFile->AddAlignedTemplate(&node);
    result.position = positionIndex;
    result.vector = vectorIndex;
    result.factor = factorIndex;
    return result;
}

} // namespace GraphicsStructures

#include "Gff4/FieldIds.h"
#include <string.h>

namespace GraphicsStructures
{
static __forceinline unsigned int AllocStringList(Gff4::FlatFile *file, unsigned int count)
{
    if (count == 0)
        return ~0u;
    unsigned int offset = file->AppendData(4, 4, 0, true, count);
    file->refs.insert(Gff4::FlatFile::RefMap::value_type(offset, 0x8000000e));
    return offset;
}

static __forceinline void SetListField(Gff4::FlatRef &root, unsigned int id, unsigned int offset)
{
    Gff4::TemplateView view;
    root.SetOffsetField(root.GetTemplateView(&view)->FindFieldById(id), offset);
}

typedef std::pair<Gff4::FlatFile *, unsigned int> StringListRef;

static __forceinline int AddListString(Gff4::FlatFile *file, const wchar_t *text)
{
    return file->AddString(&text);
}

static __forceinline void StoreListString(StringListRef list, unsigned int i, const ECBase::ECString &str)
{
    int value = AddListString(list.first, str.c_str());
    unsigned char *base = list.first->data.Begin();
    memcpy(base + (list.second + (i + 1) * sizeof(unsigned int)), &value, sizeof(value));
}

// FUNCTION: 0x0056FA20
unsigned char Morph::Write(unsigned int platformTag, void **outData, unsigned int *outSize)
{
    if (name.empty())
        return false;
    Gff4::FlatFile file(0x50524f4d, 0x312e3056);
    NodeTemplates templates = AddNodeTemplates(&file);
    Gff4::Template def(0x70726f6d);
    AddNodeField(def, Gff4::FieldId::Name, 14);
    AddNodeField(def, Gff4::FieldId::MorphParts, 0x8000000e);
    AddNodeField(def, Gff4::FieldId::MorphTintFileNames, 0x8000000e);
    AddNodeField(def, Gff4::FieldId::MorphNodes, templates.node | 0xc0000000);
    file.SetRootTemplate(&def);
    Gff4::FlatRef root;
    file.GetRootRef(&root);
    root.SetStringField(Gff4::FieldId::Name, &name);

    unsigned int partOffset = AllocStringList(root.file, partNames.size());
    SetListField(root, Gff4::FieldId::MorphParts, partOffset);
    {
        Gff4::FlatRef list;
        list.file = root.file;
        list.offset = partOffset;
        for (unsigned int i = 0; i < partNames.size(); ++i)
            list.SetStringElement(i, const_cast<wchar_t *>(partNames[i].c_str()));
    }

    unsigned int tintOffset = AllocStringList(root.file, tintFileNames.size());
    SetListField(root, Gff4::FieldId::MorphTintFileNames, tintOffset);
    {
        StringListRef list;
        list.first = root.file;
        list.second = tintOffset;
        for (unsigned int i = 0; i < tintFileNames.size(); ++i)
            StoreListString(list, i, tintFileNames[i]);
    }
    unsigned int nodeOffset = root.file->AllocStructArray(templates.node, nodes.map.size(), 0);
    SetListField(root, Gff4::FieldId::MorphNodes, nodeOffset);
    Gff4::FlatListRef first;
    root.file->GetOffsetFirstRefAt(&first, nodeOffset);
    unsigned int i = 0;
    NodeMap::Cursor cursor = nodes.First();
    while (cursor.second)
    {
        Gff4::TemplateView view;
        Gff4::FlatRef ref;
        first.GetElement(ref, i, view);
        const ECBase::ECString &key = cursor.second ? cursor.first->first : nodes.name;
        nodes.GetValue(cursor).Write(&ref, key, templates);
        nodes.Next(cursor);
        ++i;
    }

    unsigned char *image;
    int size;
    file.BuildImage(platformTag, &image, &size);
    *outSize = size;
    if (size == 0)
        *outData = 0;
    else
    {
        *outData = ::operator new(size);
        memcpy(*outData, image, size);
    }
    return true;
}

#undef SPEEDTREE_LOD_MIN
#undef SPEEDTREE_LOD_MAX

} // namespace GraphicsStructures

static __forceinline void SetMin(Math::AABB &box, float v)
{
    box.min.x = v;
    box.min.y = v;
    box.min.z = v;
    box.UpdateCenter();
}

static __forceinline void SetMax(Math::AABB &box, float v)
{
    box.max.x = v;
    box.max.y = v;
    box.max.z = v;
    box.UpdateCenter();
}

namespace SpeedTree
{
extern Math::VectorUA4f CameraAngles; // 0x00C31708

}

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements); // 0x0053AFF0

static __forceinline void *ParameterName(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}

} // namespace GraphicsStructures

// FUNCTION: 0x00571510
float *GraphicsStructures::SpeedTreeForest::GetModelWorldMatrix()
{
    return (float *)&matB;
}
