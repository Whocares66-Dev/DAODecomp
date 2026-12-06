// The original translation unit of the object 0x00569090..0x00571520 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Math/Float4.h"
#include "Math/VectorUA4f.h"

typedef ECBase::ECDynArray<Math::VectorUA4f> VectorParameterArray;

// These container operations are called out of line in the morph writer.
template __declspec(noinline) std::vector<const float *>::~vector();

template __declspec(noinline) std::vector<unsigned>::~vector();

template __declspec(noinline) std::vector<ECBase::ECString>::~vector();

template __declspec(noinline) std::vector<VectorParameterArray *>::~vector();

template __declspec(noinline) std::vector<Math::VectorUA4f>::~vector();

template __forceinline ECBase::ECDynArray<const float *>::~ECDynArray();

template __forceinline ECBase::ECDynArray<unsigned>::~ECDynArray();

template __forceinline ECBase::ECDynArray<ECBase::ECString>::~ECDynArray();

template __forceinline ECBase::ECDynArray<VectorParameterArray *>::~ECDynArray();

template __forceinline ECBase::ECDynArray<Math::VectorUA4f>::~ECDynArray();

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

#include "GraphicsStructures/VertexElement.h"
#include "Gff4/FlatFile.h"
#include "Gff4/FlatRef.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Gff4/FlatListRef.h"
#include "Gff4/FieldIds.h"
#include "GraphicsStructures/SpeedTreeForest.h"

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
    const Math::VectorUA4f &CheckedAtOffset(unsigned int index, unsigned int byteOffset) const
    {
        if (!(index < InlineSize()))
            _invalid_parameter_noinfo();
        return *reinterpret_cast<const Math::VectorUA4f *>(reinterpret_cast<const char *>(this->_Myfirst) + byteOffset);
    }
    __forceinline const Math::VectorUA4f &AtByteOffset(unsigned int index, unsigned int byteOffset) const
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

namespace GraphicsStructures
{
unsigned int GetVertexStride(VertexElement *);

}

static __forceinline WideStringStream *WriteMorphXmlFloatRef(WideStringStream *s, const float &v)
{
    WriteMorphXmlFloat(s, v);
    return s;
}

#include "Math/Point4f.h"

void __cdecl _invalid_parameter_noinfo();

struct FlatRefLocal
{
    int v[4];
};

void _invalid_parameter_noinfo();

#include <wchar.h>
#include "Gff4/TypeWord.h"
#include <algorithm>
#include <new>
#include <string.h>

namespace Gff4
{
static __forceinline void InitializeField(Field &field, unsigned int id, unsigned int type, unsigned int offset)
{
    memset(&field, 0, sizeof(field));
    field.label = id;
    field.typeWord = type;
    field.offset = offset;
}

static __forceinline int AddUniqueTemplate(ECBase::ECDynArray<Template> &templates, const Template &sorted)
{
    int idx = templates.IndexOf(sorted);
    if (idx == -1)
    {
        idx = templates.size();
        templates.push_back(sorted);
    }
    return idx;
}

} // namespace Gff4

#include "GraphicsStructures/ObjectBlueprint.h"
#include "GUI/HeadPreset.h"
#include "StringMap.h"
#include <vector>

namespace ECBase
{
inline size_t hash_value(const ECString &value)
{
    return stdext::hash_value(value.textref());
}

} // namespace ECBase

typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BlueprintHandle;

typedef GraphicsStructures::Morph::TargetEntry TargetEntry;

typedef GraphicsStructures::Morph::TargetMap TargetMap;

typedef StringMap<GraphicsStructures::Morph::TargetNode, ECBase::ECString>::Map TargetNodeTable;
typedef stdext::_Hmap_traits<ECBase::ECString, GraphicsStructures::Morph::TargetNode, TargetNodeTable::key_compare,
                             TargetNodeTable::allocator_type, false>
    TargetNodeTraits;
template <> __forceinline TargetNodeTraits::_Hmap_traits(const key_compare &) : comp()
{
}
// The engine's string-keyed hash traits carry no comparator state, so _Copy
// omits `this->comp = _Right.comp` (449 bytes, catch at +0x159, 0x0056A470 / EH 0x00BA9530).
template <> inline void stdext::_Hash<TargetNodeTraits>::_Copy(const _Myt &_Right)
{
    _Vec.resize(_Right._Vec.size(), end());
    _Mask = _Right._Mask;
    _Maxidx = _Right._Maxidx;
    _List.clear();

    try
    {
        _List.insert(end(), _Right._List.begin(), _Right._List.end());
    }
    catch (...)
    {
        _List.clear();
        std::fill(_Vec.begin(), _Vec.end(), end());
        throw;
    }

    iterator _Whereto = begin();
    const_iterator _Wherefrom = _Right.begin();
    for (size_type _Bucket = 0; _Bucket < _Vec.size();)
        if (_Right._Vec[_Bucket] == _Wherefrom)
            _Vec[_Bucket] = _Whereto, ++_Bucket;
        else
            ++_Whereto, ++_Wherefrom;
}

template <class T, class K> typename StringMap<T, K>::Cursor StringMap<T, K>::Find(const K &key)
{
    Cursor r;
    r.second = false;
    typename Map::iterator i = map.find(key);
    if (i != map.end())
    {
        r.second = true;
        r.first = i;
    }
    return r;
}

template <> __declspec(noinline) TargetMap::StringMap(TargetEntry value);

template <> inline __declspec(noinline) TargetMap::~StringMap();

template <> bool TargetMap::Insert(const ECBase::ECString &key, const TargetEntry &value);

template <>
StringMap<GraphicsStructures::Morph::NodeInfo, ECBase::ECString>::StringMap(GraphicsStructures::Morph::NodeInfo);

// Vector components accumulate by node name and then by material parameter name.
typedef ECBase::ECDynArray<Math::VectorUA4f> ParameterArray;

typedef StringMap<ParameterArray, ECBase::ECString> ParameterMap;

typedef StringMap<ParameterMap, ECBase::ECString> NodeParameters;

typedef ParameterMap::Map ParameterTable;
typedef NodeParameters::Map NodeParameterTable;
typedef stdext::_Hmap_traits<ECBase::ECString, ParameterArray, ParameterTable::key_compare,
                             ParameterTable::allocator_type, false>
    ParameterTraits;
typedef stdext::_Hmap_traits<ECBase::ECString, ParameterMap, NodeParameterTable::key_compare,
                             NodeParameterTable::allocator_type, false>
    NodeParameterTraits;

template <> __forceinline ParameterTraits::_Hmap_traits(const key_compare &) : comp()
{
}
template <> inline void stdext::_Hash<ParameterTraits>::_Copy(const _Myt &_Right)
{
    _Vec.resize(_Right._Vec.size(), end());
    _Mask = _Right._Mask;
    _Maxidx = _Right._Maxidx;
    _List.clear();

    try
    {
        _List.insert(end(), _Right._List.begin(), _Right._List.end());
    }
    catch (...)
    {
        _List.clear();
        std::fill(_Vec.begin(), _Vec.end(), end());
        throw;
    }

    iterator _Whereto = begin();
    const_iterator _Wherefrom = _Right.begin();
    for (size_type _Bucket = 0; _Bucket < _Vec.size();)
        if (_Right._Vec[_Bucket] == _Wherefrom)
            _Vec[_Bucket] = _Whereto, ++_Bucket;
        else
            ++_Whereto, ++_Wherefrom;
}
template <> __forceinline NodeParameterTraits::_Hmap_traits(const key_compare &) : comp()
{
}

template <>
inline ParameterMap::StringMap(ParameterArray value)
    : map(Map::key_compare(), Map::allocator_type()), defaultValue(value)
{
}

typedef GraphicsStructures::Morph::NodeMap::Map MorphNodes;

template <> MorphNodes::mapped_type &MorphNodes::operator[](const ECBase::ECString &);

template <class M>
static __forceinline const ECBase::ECString &ParameterName(const M &map, const typename M::Cursor &cursor)
{
    return cursor.second ? cursor.first->first : map.name;
}

template <class M>
static __forceinline typename M::Map::mapped_type *FindParameter(M &parameters, const ECBase::ECString &key)
{
    if (!parameters.map.empty())
    {
        typename M::Map::iterator it = parameters.map.find(key);
        if (it != parameters.map.end())
            return &it->second;
    }
    return &parameters.defaultValue;
}

// The material builder's source file (0x00508D50..0x0050D8F0):
// MaterialBuilderXML2 and its element builders (the Temp classes), in the exe's
// order. Their functions are interleaved in the exe, so they were one
// translation unit.
#include "Renderer/FrameBufferEffect.h"
#include "Graphics/TemplateShaderParamRef.h"
#include "Math/Vector4f.h"
#include "Animation/KeyTrack.h"
#include "XMLParser2/IXMLParser.h"
#include "XMLParser2/XMLBuilderBase.h"
#include "XMLParser2/ExpatApi.h"
#include "Graphics/MaterialBuilderXML2.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialBuilderTemp.h"
#include "Graphics/MaterialTemp.h"
#include "Graphics/MaterialSemanticTemp.h"
#include "Graphics/MaterialLogicTemp.h"
#include "Graphics/MaterialLogicTestTemp.h"
#include "Graphics/MaterialTechniqueTemp.h"
#include "Graphics/MaterialPassTemp.h"
#include "Graphics/MaterialParamTemp.h"
#include "Graphics/MaterialInternalParamTemp.h"
#include "Graphics/MaterialEffectParamTemp.h"
#include "Graphics/MaterialRequiredStreamTemp.h"
#include "Graphics/MaterialEffectStageTemp.h"
#include "Graphics/MaterialParamSetTemp.h"
#include "Graphics/MaterialParamSetRef.h"
#include "Graphics/MaterialUnknownTemp.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialEffectPass.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "Graphics/MaterialArtVector4f.h"
#include "Graphics/MaterialArtFloat.h"
#include "Graphics/MaterialArtMatrix4x4f.h"
#include "Graphics/MaterialArtEffectTexture.h"
#include "Graphics/MaterialParam.h"
#include "Graphics/MaterialParamRef.h"
#include "Graphics/MaterialParamVector4Array.h"
#include "Graphics/MaterialTextureParamRef.h"
#include "Graphics/TemplateShaderParam.h"
#include "Graphics/MaterialLogicBlock.h"
#include "ECBase/ECDynArrayOps.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafePointerList.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECStringHashParams.h"

namespace Math
{
struct Matrix4x4f;

struct Vector4f;

struct Color4f;

} // namespace Math

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

// the address library's String: the engine's text-to-number helpers, called on
// an ECString

// the exe calls these vector members out of line (one folded body each:
// 0x0049D170 for 4-byte elements, 0x0040AB40 for strings). The 4-byte one's
// body is visible here, as the original unit's <vector> gave it, but not
// inlined: StartElement's cleanup-state stores land as in the exe only when the
// optimizer sees what push_back touches (an address passed to a call whose body
// is hidden counts as escaped; dev/compiler_tips.md). Why the original did not
// inline these in-class STL members is open (dev/2026-11-24-open-shims.md).
template <> inline __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int &_Val)
{
    if (size() < capacity())
        _Mylast = _Ufill(_Mylast, 1, _Val);
    else
        insert(end(), _Val);
}

// <windows.h> (through MaterialTechnique.h) maps FindResource to
// FindResourceW/A; the engine member is FindResource
#undef FindResource

namespace Renderer
{
FrameBufferEffect *__cdecl FindFrameBufferEffect(ECBase::ECString *name);

void __cdecl ProcessFBEffectRequests();

void QueueFBEffectRequest(FrameBufferEffect *owner, const ECBase::ECString &file, const ECBase::ECString &effect);

} // namespace Renderer

namespace Graphics
{
class ShaderParamValue
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(void *v);
};

} // namespace Graphics

// FUNCTION: 0x004F71A0 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::CopyFrom
template <>
void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::CopyFrom(
    const Multithreading::SynchSafePointer<GraphicsStructures::Morph> &other)
{
    if (this != &other)
    {
        target = other.target;
        weak = other.weak;
        if (target != 0)
        {
            static_cast<const GraphicsStructures::Morph *>(target)->AddHolder(this, weak);
        }
    }
}

// FUNCTION: 0x004FA0E0 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeWeak
template <> void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeWeak()
{
    if (!weak)
    {
        weak = true;
        if (target != 0)
        {
            target->ReleaseStrong();
        }
    }
}

namespace GraphicsStructures
{
// FUNCTION: 0x00569090
ECBase::ECDynArray<Math::VectorUA4f> *Morph::NodeInfo::FindVector4ArrayParameter(void *name)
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

// FUNCTION: 0x00569130
template <> bool Multithreading::SynchSafePointer<int>::operator==(const SynchSafePointer &other) const
{
    return target == other.target;
}

// From src/Resources/0x00569170_Gff4_FlatRef_SetVector4Field.cpp
// FUNCTION: 0x00569170
void Gff4::FlatRef::SetVector4Field(void *field, const float *v)
{
    if (field)
    {
        __m128 *p = (__m128 *)GetFieldPtr(field);
        *p = *(const __m128 *)v;
    }
}

// From src/Resources/0x005691A0_Gff4_FlatRef_SetDwordField.cpp
// FUNCTION: 0x005691A0
inline __declspec(noinline) void Gff4::FlatRef::SetDwordField(void *field, const unsigned int *v)
{
    if (field)
    {
        unsigned int *p = (unsigned int *)GetFieldPtr(field);
        *p = *v;
    }
}

// From src/Resources/0x005691C0_Gff4_FlatRef_SetFloatField.cpp
// FUNCTION: 0x005691C0
inline __declspec(noinline) void Gff4::FlatRef::SetFloatField(void *field, const float *v)
{
    if (field != 0)
    {
        float *p = (float *)GetFieldPtr(field);
        *p = *v;
    }
}

// From src/Resources/0x005691E0_Gff4_FlatRef_SetOffsetFieldById.cpp
// FUNCTION: 0x005691E0
void Gff4::FlatRef::SetOffsetFieldById(int fieldId, unsigned int offset)
{
    Gff4::TemplateView buf;
    SetOffsetField(((TemplateView *)GetTemplateView(&buf))->FindFieldById(fieldId), offset);
}

// From src/Resources/0x00569220_Gff4_FlatRef_GetStructListElement.cpp
// FUNCTION: 0x00569220
void *Gff4::FlatRef::GetStructListElement(void *out, unsigned int index)
{
    TemplateView view;
    unsigned int size = file->GetTemplateView(&view, dataOffset)->GetStructSize();
    ((FlatRef *)out)->Set(file, dataOffset, size * index + 4 + offset);
    return out;
}

// FUNCTION: 0x00569410 ECBase::ECDynArray<Math::VectorUA4f>::GetAt
template <> inline __declspec(noinline) void *ECBase::ECDynArray<Math::VectorUA4f>::GetAt(unsigned int index)
{
    return index < size() ? &(*this)[index] : &s_default;
}

void *EmitVectorUA4fGetAt(ECBase::ECDynArray<Math::VectorUA4f> *arr, unsigned int index)
{
    return arr->GetAt(index);
}

// From src/Resources/0x00569450_Gff4_FlatRef_SetVector4FieldById.cpp
// FUNCTION: 0x00569450
void Gff4::FlatRef::SetVector4FieldById(unsigned int fieldId, const float *v)
{
    Gff4::TemplateView out;
    SetVector4Field(((Gff4::TemplateView *)GetTemplateView(&out))->FindFieldById(fieldId), v);
}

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
        Map<unsigned, ECBase::ECDynArray<Math::VectorUA4f> > &m = material->vector4ArrayDefaults;
        Map<unsigned, ECBase::ECDynArray<Math::VectorUA4f> >::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it))
        {
            void *name = names->GetName(m.Key(it));
            if (remove)
                instance->RemoveVector4ArrayParameter(name);
            else
                instance->SetVector4ArrayParameter(
                    name, const_cast<ECBase::ECDynArray<Math::VectorUA4f> *>(&m.Value(it)), false);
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

// FUNCTION: 0x00569BA0 StringMap<GraphicsStructures::Morph::NodeInfo,ECBase::ECString>::GetValueOrDefault
template const GraphicsStructures::Morph::NodeInfo &GraphicsStructures::Morph::NodeMap::GetValueOrDefault(
    const GraphicsStructures::Morph::NodeMap::ConstCursor &) const;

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

// FUNCTION: 0x00569F00
template <> bool WStringMap<unsigned int>::Contains(const ECBase::ECString &key)
{
    return map.find(key) != map.end();
}

// FUNCTION: 0x0056A2A0 StringMap<GraphicsStructures::Morph::NodeInfo,ECBase::ECString>::~StringMap
template GraphicsStructures::Morph::NodeMap::~StringMap();

// FUNCTION: 0x0056A3F0 stdext::_Hash<GraphicsStructures::Morph::NodeInfo>::_Hash

// From src/Resources/0x0056AE80_Gff4_FlatFile_SetRootTemplate.cpp
typedef ECBase::ECHashMap<ECBase::ECString, unsigned int> MorphIndexedStringMap;
typedef MorphIndexedStringMap::Base::_Mybase MorphIndexedStringHash;

// FUNCTION: 0x0056A470 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,unsigned int,ECBase::ECHashParams<ECBase::ECString>,std::allocator<std::pair<ECBase::ECString const ,unsigned int> >,0> >::_Copy
template void MorphIndexedStringHash::_Copy(const MorphIndexedStringHash &);

// FUNCTION: 0x0056ACE0 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,unsigned int,ECBase::ECHashParams<ECBase::ECString>,std::allocator<std::pair<ECBase::ECString const ,unsigned int> >,0> >::_Hash
template MorphIndexedStringHash::_Hash(const MorphIndexedStringHash &);

// FUNCTION: 0x0056AE80
unsigned int Gff4::FlatFile::SetRootTemplate(void *tmpl)
{
    // the aligned copy is the call's temporary, destroyed after Reset
    return Reset(MakeAlignedStruct(*(Template *)tmpl));
}

typedef StringMap<GraphicsStructures::Morph::NodeInfo, ECBase::ECString>::Map MorphNodeTable;
typedef stdext::_Hmap_traits<ECBase::ECString, GraphicsStructures::Morph::NodeInfo, MorphNodeTable::key_compare,
                             MorphNodeTable::allocator_type, false>
    MorphNodeTraits;
template <> __forceinline MorphNodeTraits::_Hmap_traits(const key_compare &) : comp()
{
}

// FUNCTION: 0x0056AF20 stdext::hash_map<ECBase::ECString,GraphicsStructures::Morph::NodeInfo,stdext::hash_compare<ECBase::ECString,std::less<ECBase::ECString> >,std::allocator<std::pair<ECBase::ECString const ,GraphicsStructures::Morph::NodeInfo> > >::operator[]
template <> MorphNodeTable::mapped_type &MorphNodeTable::operator[](const ECBase::ECString &_Keyval)
{
    iterator _Where = this->find(_Keyval);
    if (_Where == this->end())
        _Where = this->insert(value_type(_Keyval, mapped_type())).first;
    return ((*_Where).second);
}

// FUNCTION: 0x0056B040
template <>
StringMap<GraphicsStructures::Morph::NodeInfo, ECBase::ECString>::StringMap(GraphicsStructures::Morph::NodeInfo value)
    : map(MorphNodeTable::key_compare(), MorphNodeTable::allocator_type()), defaultValue(value)
{
}

template <> bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// FUNCTION: 0x0056B110
template <> Multithreading::SynchSafePointerList<GraphicsStructures::Morph>::SynchSafePointerList()
{
    this->strongCount = 0;
}

// From src/Resources/0x0056B160_Gff4_FlatFile_AppendArray.cpp
// FUNCTION: 0x0056B160
unsigned int Gff4::FlatFile::AppendArray(unsigned int count, const void *data)
{
    if (count == 0)
    {
        return 0xffffffff;
    }
    unsigned int r = AppendData(4, 4, data, true, count);
    refs.insert(RefMap::value_type(r, 0x80000008));
    return r;
}

// From src/Resources/0x0056B1C0_Gff4_FlatFile_AddBlob16.cpp
// FUNCTION: 0x0056B1C0
int Gff4::FlatFile::AddBlob16(unsigned int count, void *src)
{
    if (count == 0)
    {
        return -1;
    }
    int r = AppendData(0x10, 0x10, src, true, count);
    refs.insert(RefMap::value_type(r, 0x8000000c));
    return r;
}

// From src/Resources/0x0056B220_Gff4_FlatFile_AddString.cpp
// FUNCTION: 0x0056B220
inline __declspec(noinline) int Gff4::FlatFile::AddString(void *name)
{
    wchar_t *s = *(wchar_t **)name;
    if (s == 0 || *s == L'\0')
    {
        return -1;
    }
    ECBase::ECString key(s);
    unsigned int result;
    if (strings.Contains(key))
    {
        unsigned int *v = &strings.GetOrDefault(key);
        return *v;
    }
    short *data = *(short **)name;
    unsigned int r = AppendData(2, 2, data, true, wcslen((wchar_t *)data) + 1);
    unsigned int value = r;
    refs.insert(RefMap::value_type(r, 0xE));
    strings.Insert(key, value);
    result = r;
    return result;
}

// FUNCTION: 0x0056B340
template <> Multithreading::SynchSafePointerList<GraphicsStructures::Morph>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<GraphicsStructures::Morph> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<GraphicsStructures::Morph> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}

// FUNCTION: 0x0056B400
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::Morph::FindBlueprintNode(
    const Multithreading::SynchSafePointer<ObjectBlueprint> &blueprintHandle, const ECBase::ECString &name)
{
    if (!blueprintHandle.IsValid())
    {
        return 0;
    }
    Multithreading::SynchSafePointer<ObjectBlueprint> &bh =
        const_cast<Multithreading::SynchSafePointer<ObjectBlueprint> &>(blueprintHandle);
    TargetMap::Cursor cur = targets.Find(bh.Get()->name);
    if (cur.second && targets.GetValue(cur).first == blueprintHandle)
    {
        TargetNodeMap &inner = const_cast<TargetNodeMap &>(
            targets.GetValueOrDefault(reinterpret_cast<const TargetMap::ConstCursor &>(cur)).second);
        TargetNodeMap::Cursor innerCur = inner.Find(name);
        if (innerCur.second)
        {
            return inner.GetValueOrDefault(reinterpret_cast<const TargetNodeMap::ConstCursor &>(innerCur)).node;
        }
        ObjectNodeBlueprint *node = bh.Get()->FindNodeByName(name);
        TargetNode entry = {node};
        inner.Insert(name, entry);
        return node;
    }
    return bh.Get()->FindNodeByName(name);
}

namespace GraphicsStructures
{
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
                            __pragma(inline_depth(0)) unsigned int count = value.size();
                            __pragma(inline_depth(255)) if (count > 0)
                            {
                                unsigned int byteOffset = 0;
                                do
                                {
                                    const Math::VectorUA4f &elemW =
                                        static_cast<const Float4ArrayView &>(value).AtByteOffset(i, byteOffset);
                                    const Math::VectorUA4f &elemZ =
                                        static_cast<const Float4ArrayView &>(value).AtByteOffset(i, byteOffset);
                                    const Math::VectorUA4f &elemY =
                                        static_cast<const Float4ArrayView &>(value).AtByteOffset(i, byteOffset);
                                    const Math::VectorUA4f &elemX =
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
                                    __pragma(inline_depth(0)) count = value.size();
                                    __pragma(inline_depth(255))
                                } while (i < count);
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

} // namespace GraphicsStructures

// From src/Resources/0x0056C5F0_Gff4_FlatRef_SetStringElement.cpp
// FUNCTION: 0x0056C470 ECBase::ECHashMap<ECBase::ECString,unsigned int,ECBase::ECHashParams<ECBase::ECString> >::ECHashMap
template MorphIndexedStringMap::ECHashMap(const MorphIndexedStringMap &);

// FUNCTION: 0x0056C4D0 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,ECBase::ECDynArray<Math::VectorUA4f>,stdext::hash_compare<ECBase::ECString,std::less<ECBase::ECString> >,std::allocator<std::pair<ECBase::ECString const ,ECBase::ECDynArray<Math::VectorUA4f> > >,0> >::_Hash<stdext::_Hmap_traits<ECBase::ECString,ECBase::ECDynArray<Math::VectorUA4f>,stdext::hash_compare<ECBase::ECString,std::less<ECBase::ECString> >,std::allocator<std::pair<ECBase::ECString const ,ECBase::ECDynArray<Math::VectorUA4f> > >,0> >

// FUNCTION: 0x0056C5F0
void Gff4::FlatRef::SetStringElement(unsigned int index, void *text)
{
    int s = file->AddString(&text);
    unsigned int *p = (unsigned int *)&file->data;
    unsigned int n = p[1];
    unsigned int off;
    unsigned int cap;
    if (n == 0 || (cap = p[2]) - n == 0)
    {
        off = 0;
    }
    else
    {
        if (n > cap)
        {
            _invalid_parameter_noinfo();
        }
        if (n < p[2])
        {
            off = n;
        }
        else
        {
            _invalid_parameter_noinfo();
            off = n;
        }
    }
    *(int *)(offset + index * 4 + 4 + off) = s;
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
    return static_cast<FlatListRef *>(file->GetOffsetFirstRefAt(static_cast<void *>(&out), offset));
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
                                             const Math::VectorUA4f &value)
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

} // namespace GraphicsStructures

// From src/Resources/0x0056CC70_Gff4_FlatRef_SetStringField.cpp
// Defined inline in include/Gff4/FlatRef.h and emitted here.
// FUNCTION: 0x0056CC70 Gff4::FlatRef::SetStringField

// From src/Resources/0x0056CE50_Gff4_FlatFile_FlatFile.cpp
// FUNCTION: 0x0056CE50
Gff4::FlatFile::~FlatFile()
{
}

namespace GraphicsStructures
{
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
        unsigned int zero = 0u;
        ref->SetDwordField(ref->GetTemplateView(&view)->FindFieldById(0x1f4d), &zero);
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
    ECBase::ECDynArray<const float *> floatValues(0);
    ECBase::ECDynArray<ECBase::ECString> floatNames(0);
    ECBase::ECDynArray<VectorParameterArray *> vectorValues(0);
    ECBase::ECDynArray<ECBase::ECString> vectorNames(0);
    ECBase::ECDynArray<ECBase::ECString> textureValues(0);
    ECBase::ECDynArray<ECBase::ECString> textureNames(0);
    ECBase::ECDynArray<unsigned> ownsVectorArray(0);
    const float *floatValue;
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
            Math::VectorUA4f *value = static_cast<Math::VectorUA4f *>(material->FindVector4Parameter(&parameterName));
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
        const float *factor = floatValues[i];
        item.SetFloatField(FindField(item, 0x59df), const_cast<float *>(factor));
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

} // namespace GraphicsStructures

typedef TargetMap::Map TargetTable;
typedef stdext::_Hmap_traits<ECBase::ECString, TargetEntry, TargetTable::key_compare, TargetTable::allocator_type,
                             false>
    TargetTraits;
template <> __forceinline TargetTraits::_Hmap_traits(const key_compare &) : comp()
{
}

// FUNCTION: 0x0056DE00 StringMap<ECBase::ECDynArray<Math::VectorUA4f>,ECBase::ECString>::StringMap<ECBase::ECDynArray<Math::VectorUA4f>,ECBase::ECString>

// FUNCTION: 0x0056DE80 StringMap<ECBase::ECDynArray<Math::VectorUA4f>,ECBase::ECString>::~StringMap<ECBase::ECDynArray<Math::VectorUA4f>,ECBase::ECString>

// FUNCTION: 0x0056DFF0 stdext::_Hash<ObjectBlueprint,TargetNode>::_Hash
// FUNCTION: 0x0056E2F0 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,ECBase::ECDynArray<Math::VectorUA4f>,stdext::hash_compare<ECBase::ECString,std::less<ECBase::ECString> >,std::allocator<std::pair<ECBase::ECString const ,ECBase::ECDynArray<Math::VectorUA4f> > >,0> >::insert

// FUNCTION: 0x0056E940
template <>
__declspec(noinline) TargetMap::StringMap(TargetEntry value)
    : map(Map::key_compare(), Map::allocator_type()), defaultValue(value)
{
}

// FUNCTION: 0x0056E9D0
template <> inline __declspec(noinline) TargetMap::~StringMap()
{
}

// From src/Rendering/0x0056EB00_GraphicsStructures_Morph_Morph.cpp
// FUNCTION: 0x0056EA70 StringMap<ECBase::ECDynArray<Math::VectorUA4f>,ECBase::ECString>::Insert

// FUNCTION: 0x0056EB00
GraphicsStructures::Morph::Morph(void *manager)
    : name(), nodes(NodeInfo()), manager(manager), partNames(0), tintFileNames(0), targets(TargetEntry())
{
}

namespace GraphicsStructures
{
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

} // namespace GraphicsStructures

// From src/Resources/0x0056F010_Gff4_FlatFile_AddSortedTemplate.cpp
// FUNCTION: 0x0056EDF0 StringMap<ECBase::ECDynArray<Math::VectorUA4f>,ECBase::ECString>::StringMap<ECBase::ECDynArray<Math::VectorUA4f>,ECBase::ECString>

// FUNCTION: 0x0056F010
int Gff4::FlatFile::AddSortedTemplate(const Template *def)
{
    return AddUniqueTemplate(templates, MakeSortedStruct(*def));
}

// From src/Resources/0x0056F0D0_Gff4_FlatFile_AddAlignedTemplate.cpp
// Defined inline in include/Gff4/FlatFile.h and emitted here.
// FUNCTION: 0x0056F0D0 Gff4::FlatFile::AddAlignedTemplate

namespace GraphicsStructures
{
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
    root.file->GetOffsetFirstRefAt(static_cast<void *>(&first), nodeOffset);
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

} // namespace GraphicsStructures

// FUNCTION: 0x0056FFF0
template <> bool TargetMap::Insert(const ECBase::ECString &key, const TargetEntry &value)
{
    return map.insert(Map::value_type(key, value)).second;
}

// FUNCTION: 0x00570080 stdext::_Hash<StringMap,ECDynArray<VectorUA4f>>::_Hash

// FUNCTION: 0x005701A0
void GraphicsStructures::Morph::AddTargets(const void *preset)
{
    const GUI::HeadPreset *headPreset = static_cast<const GUI::HeadPreset *>(preset);
    for (unsigned int i = 0; i < headPreset->weights.size(); ++i)
    {
        const GUI::HeadPreset::ModelWeight &entry = headPreset->weights[i];
        if (entry.handle.target != 0)
        {
            BlueprintHandle &handle = const_cast<GUI::HeadPreset::ModelWeight &>(entry).handle;
            const ECBase::ECString &key = handle.Get()->name;
            bool exists = targets.HasKey(key);
            if (exists)
            {
                const ECBase::ECString &key2 = handle.Get()->name;
                if (targets.FindOrDefault(key2)->first == handle)
                {
                    continue;
                }
            }
            TargetEntry value;
            value.first = entry.handle;
            targets.Insert(handle.Get()->name, value);
        }
    }
}

// FUNCTION: 0x005703C0
template <>
NodeParameters::StringMap(ParameterMap value)
    : map(NodeParameters::Map::key_compare(), NodeParameters::Map::allocator_type()), defaultValue(value)
{
}

// From src/Rendering/0x00570450_StringMap_StringMap.cpp
// FUNCTION: 0x00570450
template <> NodeParameters::~StringMap()
{
}

// FUNCTION: 0x00570AA0 StringMap<StringMap<ECBase::ECDynArray<Math::VectorUA4f>,ECBase::ECString>,ECBase::ECString>::Insert

// FUNCTION: 0x00570B30
void GraphicsStructures::Morph::ApplyMaterialParameters(const void *source)
{
    const GUI::HeadPreset *preset = static_cast<const GUI::HeadPreset *>(source);
    NodeParameters values(static_cast<const ParameterMap &>(ParameterMap(ParameterArray(0u))));

    for (unsigned i = 0; i < preset->values.size(); ++i)
    {
        const GUI::HeadPreset::MaterialValue &param = preset->values[i];
        NodeInfo &node = nodes.map[param.name];
        if (!node.material)
            node.material = new Graphics::MaterialObject(manager);
        if (param.component < 0)
        {
            node.material->SetFloatParameter(const_cast<ECBase::ECString *>(&param.value), param.weight);
        }
        else
        {
            if (!values.HasKey(param.name))
            {
                ParameterMap initial(ParameterArray(0u));
                values.Insert(param.name, initial);
            }
            if (!values.FindOrDefault(param.name)->HasKey(param.value))
            {
                ParameterArray initial(0u);
                values.FindOrDefault(param.name)->Insert(param.value, initial);
            }
            ParameterArray *array = values.FindOrDefault(param.name)->FindOrDefault(param.value);
            if (array->InlineSize() <= static_cast<unsigned>(param.component) / 4)
                array->Resize(param.component / 4 + 1, Math::Float4::Zero());
            Math::VectorUA4f &vector = (*array)[param.component / 4];
            switch (param.component % 4)
            {
            case 0:
                vector.x = param.weight;
                break;
            case 1:
                vector.y = param.weight;
                break;
            case 2:
                vector.z = param.weight;
                break;
            case 3:
                vector.w = param.weight;
                break;
            }
        }
    }

    for (unsigned i = 0; i < preset->materials.size(); ++i)
    {
        const GUI::HeadPreset::MaterialVector &param = preset->materials[i];
        NodeInfo &node = nodes.map[param.material];
        if (!node.material)
            node.material = new Graphics::MaterialObject(manager);
        if (!values.HasKey(param.material))
        {
            ParameterMap initial(ParameterArray(0u));
            values.Insert(param.material, initial);
        }
        if (!FindParameter(values, param.material)->HasKey(param.parameter))
        {
            ParameterArray initial(0u);
            FindParameter(values, param.material)->Insert(param.parameter, initial);
        }
        ParameterArray *array = FindParameter(*FindParameter(values, param.material), param.parameter);
        if (array->InlineSize() <= static_cast<unsigned>(param.component))
            array->Resize(param.component + 1, Math::Float4::Zero());
        Math::VectorUA4f &vector = (*array)[param.component];
        vector.Math::VectorUA4f::VectorUA4f(&param.vector);
    }

    NodeParameters::Cursor nodeCursor = values.First();
    while (nodeCursor.second)
    {
        NodeInfo &node = nodes.map[ParameterName(values, nodeCursor)];
        ParameterMap &inner = values.GetValue(nodeCursor);
        ParameterMap::Cursor parameterCursor = inner.First();
        while (parameterCursor.second)
        {
            ParameterArray &array = inner.GetValue(parameterCursor);
            if (array.InlineSize() == 1)
                node.material->SetVector4Parameter(
                    const_cast<ECBase::ECString *>(&ParameterName(inner, parameterCursor)),
                    reinterpret_cast<const Math::Float4 &>(array[0]));
            else
                node.material->SetVector4ArrayParameter(
                    const_cast<ECBase::ECString *>(&ParameterName(inner, parameterCursor)), &array);

            inner.Next(parameterCursor);
        }
        values.Next(nodeCursor);
    }

    for (unsigned i = 0; i < preset->textures.size(); ++i)
    {
        const GUI::HeadPreset::Texture &param = preset->textures[i];
        NodeInfo &node = nodes.map[param.part];
        if (!node.material)
            node.material = new Graphics::MaterialObject(manager);
        if (param.texture.empty())
        {
            static Multithreading::SynchSafePointer<Graphics::Texture> s_nullTexture(0);
            node.material->SetTextureParameter(&param.parameter, s_nullTexture);
        }
        else
            node.material->SetTextureParameterByName(const_cast<ECBase::ECString *>(&param.parameter),
                                                     const_cast<ECBase::ECString *>(&param.texture));
    }
}

// FUNCTION: 0x00571500
const ECBase::ECString *Graphics::MaterialPassTemp::GetPixelShader()
{
    return &pixelShader;
}

// FUNCTION: 0x00571510
float *GraphicsStructures::SpeedTreeForest::GetModelWorldMatrix()
{
    return (float *)&matB;
}

// Identical 60B body to ::Animation::AddScaledVector3 (0x008110F0) so /OPT:ICF folds them together.
void Animation::Animation::AddScaledVector3(void *dest, void *vec, float scale)
{
    const Math::Vector4f &source = *static_cast<const Math::Vector4f *>(vec);
    Math::Vector4f scaled(source.x * scale, source.y * scale, source.z * scale);
    Math::Vector4f *destination = static_cast<Math::Vector4f *>(dest);
    destination->v = _mm_add_ps(destination->v, scaled.v);
}
