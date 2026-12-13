// The Morph functions end before the two shared ObjectNodeBlueprint getters at 0x00571500.

#include "PCH/GraphicsPCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"
#include "Graphics/VectorParameterArray.h"
#include "GraphicsStructures/Morph.h"
#include "Graphics/VertexRenderStream.h"
#include "ECMemory/ECMemory.h"
#include "Gff4/Field.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialObject.h"
#include "WideStringStream.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialParameterNames.h"
#include "TexManager/TextureManager.h"
#include "GraphicsStructures/VertexElement.h"
#include "Gff4/FlatFile.h"
#include "Gff4/FlatRef.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Gff4/FlatListRef.h"
#include "Gff4/FieldIds.h"
#include "Math/Point4f.h"
#include "Gff4/TypeWord.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GUI/HeadPreset.h"
#include "Math/Vector4f.h"
#include "Multithreading/SynchSafePointerList.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECStringHashParams.h"
#include <algorithm>
#include <d3d9.h>
#include <new>
#include <string.h>
#include <vector>
#include <wchar.h>

// FUNCTION: 0x00ACF950 `dynamic initializer for 'ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::s_default''
// FUNCTION: 0x00AD5F20 `dynamic atexit destructor for 'ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::s_default''
// FUNCTION: 0x00ACF970 `dynamic initializer for 'ECBase::ECDynArray<GUI::HeadPreset::MaterialValue>::s_default''
// FUNCTION: 0x00AD5F00 `dynamic atexit destructor for 'ECBase::ECDynArray<GUI::HeadPreset::MaterialValue>::s_default''
// FUNCTION: 0x00ACF990 `dynamic initializer for 'ECBase::ECDynArray<GUI::HeadPreset::MaterialVector>::s_default''
// FUNCTION: 0x00AD5EF0 `dynamic atexit destructor for 'ECBase::ECDynArray<GUI::HeadPreset::MaterialVector>::s_default''
// FUNCTION: 0x00ACF9B0 `dynamic initializer for 'ECBase::ECDynArray<GUI::HeadPreset::Texture>::s_default''
// FUNCTION: 0x00AD5EE0 `dynamic atexit destructor for 'ECBase::ECDynArray<GUI::HeadPreset::Texture>::s_default''

typedef GraphicsStructures::Morph::TargetMap::Base MorphTargetTable;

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

typedef Map<unsigned int, TexManager::TextureManager::TexturePtr> TextureParameterMap;

// MaterialObjectInstance emits the vector size used at both loop guards in WriteXML.
extern template unsigned int std::vector<Math::VectorUA4f>::size() const;

// Keep the per-element byte stride alongside the bounds index. VC8 emits three LEAs
// for w, z and y and a direct add for x when the first pointer is read by reference.
static inline const Math::VectorUA4f &CheckedMorphVector(VectorParameterArray &values, unsigned int index,
                                                         unsigned int byteOffset)
{
    if (!(index < values.InlineSize()))
        _invalid_parameter_noinfo();
    return *reinterpret_cast<const Math::VectorUA4f *>(reinterpret_cast<const char *>(values.RawFirstRef()) +
                                                       byteOffset);
}

static inline const Math::VectorUA4f &MorphVectorAt(VectorParameterArray &values, unsigned int index,
                                                    unsigned int byteOffset)
{
    if (index < values.InlineSize())
        return CheckedMorphVector(values, index, byteOffset);
    return VectorParameterArray::s_default;
}

static __forceinline WideStringStream *WriteMorphXmlText(WideStringStream *s, const char *v)
{
    s->stream.clear();
    std::operator<<(s->stream, v);
    return s;
}

static inline void WriteMorphXmlFloat(WideStringStream *s, float v)
{
    s->stream.clear();
    s->stream << v;
}

static inline WideStringStream *WriteMorphXmlFloatRef(WideStringStream *s, const float &v)
{
    WriteMorphXmlFloat(s, v);
    return s;
}

namespace Gff4
{
static inline int AddUniqueTemplate(ECBase::ECDynArray<Template> &templates, const Template &sorted)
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

typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BlueprintHandle;

typedef GraphicsStructures::Morph::TargetEntry TargetEntry;

typedef GraphicsStructures::Morph::TargetMap TargetMap;

// Vector components accumulate by node name and then by material parameter name.
typedef ECBase::ECHashMap<ECBase::ECString, VectorParameterArray> ParameterMap;
typedef ECBase::ECHashMap<ECBase::ECString, ParameterMap> NodeParameters;

template <class M>
static inline typename M::Base::mapped_type *FindParameter(M &parameters, const ECBase::ECString &key)
{
    if (!parameters.empty())
    {
        typename M::Base::iterator it = parameters.find(key);
        if (it != parameters.end())
            return &it->second;
    }
    return &parameters.defaultValue;
}

namespace GraphicsStructures
{
// FUNCTION: 0x00569090
ECBase::ECDynArray<Math::VectorUA4f> *Morph::NodeInfo::FindVector4ArrayParameter(const ECBase::ECString *name)
{
    if (!material)
        return 0;
    return material->FindVector4ArrayParameter(name);
}

// FUNCTION: 0x005690B0
void Morph::NodeInfo::GetMemoryFootprint(int *main, int *other)
{
    if (vertexStream)
    {
        vertexStream->GetMemoryFootprint(main, other);
    }
    else
    {
        *main = 0;
        *other = 0;
    }
    *main += (vertexDeclaration ? 0x18 : 0) + 0x24;
}

// FUNCTION: 0x00569110
void Morph::NodeInfo::VisitResources(Graphics::MemoryFootprintTally *visitor)
{
    if (vertexStream)
    {
        vertexStream->CollectResourceFootprint(visitor);
    }
}

} // namespace GraphicsStructures

// FUNCTION: 0x00569170
void Gff4::FlatRef::SetVector4Field(Gff4::Field *field, const float *v)
{
    if (field)
    {
        __m128 *target = static_cast<__m128 *>(GetFieldPtr(field));
        *target = _mm_load_ps(v);
    }
}

// FUNCTION: 0x005691A0 Gff4::FlatRef::SetDwordField

// FUNCTION: 0x005691C0 Gff4::FlatRef::SetFloatField

// FUNCTION: 0x005691E0
void Gff4::FlatRef::SetOffsetFieldById(int fieldId, unsigned int offset)
{
    Gff4::TemplateView buf;
    SetOffsetField((GetTemplateView(&buf))->FindFieldById(fieldId), offset);
}

// FUNCTION: 0x00569220
Gff4::FlatRef *Gff4::FlatListRef::GetStructListElement(FlatRef *out, unsigned int i)
{
    TemplateView view;
    GetElement(*out, i, view);
    return out;
}

// FUNCTION: 0x00569410 ECBase::ECDynArray<Math::VectorUA4f>::GetAt
template <> Math::VectorUA4f *ECBase::ECDynArray<Math::VectorUA4f>::GetAt(unsigned int index)
{
    return &(*this)[index];
}

// FUNCTION: 0x00569450
void Gff4::FlatRef::SetVector4FieldById(unsigned int fieldId, const float *v)
{
    Gff4::TemplateView out;
    SetVector4Field((GetTemplateView(&out))->FindFieldById(fieldId), v);
}

// FUNCTION: 0x005694B0 std::pair<ECBase::ECString const ,GraphicsStructures::Morph::NodeInfo>::pair

namespace GraphicsStructures
{
// FUNCTION: 0x00569500
void Morph::NodeInfo::Release(Graphics::GraphicsDriver *manager)
{
    if (vertexDeclaration)
    {
        ::operator delete(vertexDeclaration);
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
    SetVector3(translation, 0.0f, 0.0f, 0.0f);
    vertexStream = 0;
    vertexDeclaration = 0;
    vertexCount = 0;
    material = 0;
    hasVertexDeltas = true;
}

// FUNCTION: 0x00569680
void Morph::VisitResources(Graphics::MemoryFootprintTally *visitor)
{
    NodeMap::Cursor pos = nodes.First();
    while (pos.second)
    {
        nodes.GetValue(pos).VisitResources(visitor);
        nodes.Next(pos);
    }
}

// FUNCTION: 0x005696E0
void Morph::NodeInfo::ApplyMaterialParams(Graphics::MaterialObjectInstance *instance, bool remove)
{
    if (!material || !instance)
        return;
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    {
        const TextureParameterMap &m = material->textureDefaults;
        TextureParameterMap::ConstIterator it;
        for (m.Begin(it); it.valid; m.Next(it))
        {
            ECBase::ECString *name = names->GetName(m.Key(it));
            if (!remove && m.Value(it).target)
                instance->SetTextureParameter(*name, TexManager::TextureManager::Get()->FindNameByTexture(m.Value(it)));
            else
                instance->RemoveTextureParameter(name);
        }
    }
    {
        Map<unsigned, VectorParameterArray> &m = material->vector4ArrayDefaults;
        Map<unsigned, VectorParameterArray>::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it))
        {
            ECBase::ECString *name = names->GetName(m.Key(it));
            if (remove)
                instance->RemoveVector4ArrayParameter(name);
            else
                instance->SetVector4ArrayParameter(*name, it.valid ? m.ValuePtr(it) : &m.defaultValue, false);
        }
    }
    {
        Map<unsigned, Math::VectorUA4f> &m = material->vector4Defaults;
        Map<unsigned, Math::VectorUA4f>::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it))
        {
            ECBase::ECString *name = names->GetName(m.Key(it));
            if (remove)
                instance->RemoveVector4Parameter(name);
            else
                instance->SetParameter(*name, m.Value(it), false);
        }
    }
    {
        Map<unsigned, float> &m = material->floatDefaults;
        Map<unsigned, float>::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it))
        {
            ECBase::ECString *name = names->GetName(m.Key(it));
            if (remove)
                instance->RemoveFloatParameter(name);
            else
                instance->SetFloatParameter(*name, it.valid ? m.ValuePtr(it) : &m.defaultValue, false);
        }
    }
    {
        Map<unsigned, Math::Matrix4x4f *> &m = material->matrixDefaults;
        Map<unsigned, Math::Matrix4x4f *>::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it))
        {
            ECBase::ECString *name = names->GetName(m.Key(it));
            if (remove)
                instance->RemoveMatrixParameter(name);
            else
            {
                const Math::Matrix4x4f *matrix = m.Value(it);
                instance->SetMatrixParameter(*name, matrix ? matrix->m : 0, false);
            }
        }
    }
}

} // namespace GraphicsStructures

// FUNCTION: 0x00569BA0 ECBase::ECHashMap<ECBase::ECString, GraphicsStructures::Morph::TargetNode>::GetValue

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
        *main += own + nodes.GetKey(pos).size() * 2;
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

// FUNCTION: 0x0056A2A0 ECBase::ECHashMap<ECBase::ECString, GraphicsStructures::Morph::NodeInfo>::~ECHashMap
template GraphicsStructures::Morph::NodeMap::~ECHashMap();

// FUNCTION: 0x0056A3F0 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,GraphicsStructures::Morph::NodeInfo>>::_Hash

// FUNCTION: 0x0056A470 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,GraphicsStructures::Morph::TargetNode>>::_Copy
// FUNCTION: 0x0056ACE0 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,GraphicsStructures::Morph::TargetNode>>::_Hash

// FUNCTION: 0x0056AE80
unsigned int Gff4::FlatFile::SetRootTemplate(Template *tmpl)
{
    // the aligned copy is the call's temporary, destroyed after Reset
    return Reset(MakeAlignedStruct(*tmpl));
}

typedef GraphicsStructures::Morph::NodeMap::Base MorphNodeTable;
// FUNCTION: 0x0056AF20 stdext::hash_map<ECBase::ECString,GraphicsStructures::Morph::NodeInfo,ECBase::ECHashParams<ECBase::ECString>,std::allocator<std::pair<ECBase::ECString const ,GraphicsStructures::Morph::NodeInfo> > >::operator[]
template MorphNodeTable::mapped_type &MorphNodeTable::operator[](const ECBase::ECString &);

// FUNCTION: 0x0056B040 ECBase::ECHashMap<ECBase::ECString,GraphicsStructures::Morph::NodeInfo>::ECHashMap

// FUNCTION: 0x0056B110 Multithreading::SynchSafePointerList<GraphicsStructures::Morph>::SynchSafePointerList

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

// FUNCTION: 0x0056B1C0
int Gff4::FlatFile::AddBlob16(unsigned int count, const void *src)
{
    if (count == 0)
    {
        return -1;
    }
    int r = AppendData(0x10, 0x10, src, true, count);
    refs.insert(RefMap::value_type(r, 0x8000000c));
    return r;
}

// FUNCTION: 0x0056B220 Gff4::FlatFile::AddString

// FUNCTION: 0x0056B340 Multithreading::SynchSafePointerList<GraphicsStructures::Morph>::~SynchSafePointerList

// FUNCTION: 0x0056B400
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::Morph::FindBlueprintNode(
    const Multithreading::SynchSafePointer<ObjectBlueprint> &blueprintHandle, const ECBase::ECString &name)
{
    if (!blueprintHandle.IsValid())
    {
        return 0;
    }
    TargetMap::Cursor cur = targets.FindCursor(blueprintHandle.Get()->name);
    const TargetMap::Cursor &found = cur;
    if (cur.second && targets.GetValue(cur).first == blueprintHandle)
    {
        TargetNodeMap &inner = targets.GetValue(found).second;
        const TargetNodeMap::Cursor innerCur = inner.FindCursor(name);
        if (innerCur.second)
        {
            return inner.GetValue(innerCur).node;
        }
        ObjectNodeBlueprint *node = blueprintHandle.Get()->FindNodeByName(name);
        TargetNode entry = {node};
        inner.Insert(name, entry);
        return node;
    }
    return blueprintHandle.Get()->FindNodeByName(name);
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
                if (element->type == D3DDECLTYPE_FLOAT4 && element->usage == D3DDECLUSAGE_POSITION &&
                    element->usageIndex == 0)
                {
                    unsigned int stride = GetVertexStride(element);
                    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
                    const char *data =
                        static_cast<const char *>(driver->LockBuffer(vertexStream, 0, vertexCount * stride, 2));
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
            Map<unsigned int, VectorParameterArray> &arrays = material->vector4ArrayDefaults;
            const Map<unsigned int, Math::VectorUA4f> &vectors = material->vector4Defaults;
            const Map<unsigned int, float> &floats = material->floatDefaults;
            const TextureParameterMap &textures = material->textureDefaults;
            if (arrays.entries.size() || vectors.entries.size() || floats.entries.size() || textures.entries.size())
            {
                WriteMorphXmlText(stream, "<MaterialObjectParameters>\n");

                {
                    TextureParameterMap::ConstIterator it;
                    for (textures.Begin(it); it.valid; textures.Next(it))
                    {
                        const ECBase::ECString &key =
                            *(Graphics::MaterialParameterNames::Get()->GetName(textures.Key(it)));
                        const ECBase::ECString &resource =
                            TexManager::TextureManager::Get()->FindNameByTexture(textures.Value(it));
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
                    Map<unsigned int, VectorParameterArray>::Iterator it;
                    for (arrays.Begin(it); it.valid; arrays.Next(it))
                    {
                        const ECBase::ECString &key =
                            *(Graphics::MaterialParameterNames::Get()->GetName(arrays.Key(it)));
                        VectorParameterArray &value = it.valid ? *arrays.ValuePtr(it) : arrays.defaultValue;
                        WriteMorphXmlText(
                            WriteMorphXmlText(stream, "\t<vector4farray Name=\"")->ResetWideStringStream(key),
                            "\" value=\"");
                        unsigned int i = 0;
                        if (value.size() > 0)
                        {
                            unsigned int byteOffset = 0;
                            do
                            {
                                const Math::VectorUA4f &elemW = MorphVectorAt(value, i, byteOffset);
                                const Math::VectorUA4f &elemZ = MorphVectorAt(value, i, byteOffset);
                                const Math::VectorUA4f &elemY = MorphVectorAt(value, i, byteOffset);
                                const Math::VectorUA4f &elemX = MorphVectorAt(value, i, byteOffset);
                                WriteMorphXmlFloat(stream, elemX.x);
                                WriteMorphXmlText(stream, " ");
                                WriteMorphXmlFloat(stream, elemY.y);
                                WriteMorphXmlText(stream, " ");
                                WriteMorphXmlFloat(stream, elemZ.z);
                                WriteMorphXmlText(stream, " ");
                                WriteMorphXmlFloat(stream, elemW.w);
                                WriteMorphXmlText(stream, " ");
                                ++i;
                                byteOffset += sizeof(Math::VectorUA4f);
                            } while (i < value.size());
                        }
                        WriteMorphXmlText(stream, "\"/>\n");
                    }
                }
                {
                    Map<unsigned int, Math::VectorUA4f>::ConstIterator it;
                    for (vectors.Begin(it); it.valid; vectors.Next(it))
                    {
                        const ECBase::ECString &key =
                            *(Graphics::MaterialParameterNames::Get()->GetName(vectors.Key(it)));
                        const Math::VectorUA4f &value = vectors.Value(it);
                        WriteMorphXmlText(WriteMorphXmlText(stream, "\t<vector4f Name=\"")->ResetWideStringStream(key),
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
                    Map<unsigned int, float>::ConstIterator it;
                    for (floats.Begin(it); it.valid; floats.Next(it))
                    {
                        const ECBase::ECString &key =
                            *(Graphics::MaterialParameterNames::Get()->GetName(floats.Key(it)));
                        const float &value = floats.Value(it);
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

// FUNCTION: 0x0056C470 ECBase::ECHashMap<ECBase::ECString,GraphicsStructures::Morph::TargetNode>::ECHashMap

// FUNCTION: 0x0056C4D0 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,ECBase::ECDynArray<Math::VectorUA4f>,ECBase::ECHashParams<ECBase::ECString>,std::allocator<std::pair<ECBase::ECString const ,ECBase::ECDynArray<Math::VectorUA4f> > >,0> >::_Hash<stdext::_Hmap_traits<ECBase::ECString,ECBase::ECDynArray<Math::VectorUA4f>,ECBase::ECHashParams<ECBase::ECString>,std::allocator<std::pair<ECBase::ECString const ,ECBase::ECDynArray<Math::VectorUA4f> > >,0> >

static inline void StoreStringIndex(unsigned char *data, unsigned offset, unsigned i, int value)
{
    memcpy(data + (offset + (i + 1) * sizeof(unsigned int)), &value, sizeof(value));
}

// FUNCTION: 0x0056C5F0
void Gff4::FlatListRef::SetStringElement(unsigned int i, const wchar_t *text)
{
    int value = file->AddString(&text);
    unsigned char *data = file->data.Begin();
    StoreStringIndex(data, offset, i, value);
}

namespace Gff4
{
static inline Field *FindFieldInView(FlatRef &ref, unsigned id)
{
    TemplateView view;
    return ref.GetTemplateView(&view)->FindFieldById(id);
}

static inline unsigned AllocateList(FlatRef &ref, const unsigned &index, unsigned count)
{
    FlatFile *file = ref.file;
    return file->AllocStructArray(index, count, 0);
}

static inline FlatListRef *GetList(FlatRef &ref, FlatListRef &out, unsigned offset)
{
    FlatFile *file = ref.file;
    return file->GetOffsetFirstRefAt(&out, offset);
}

static inline void SetStringOffset(FlatRef &ref, Field *field, const wchar_t *value)
{
    if (field)
        ref.SetOffsetField(field, ref.file->AddString(&value));
}

static inline void StringField(FlatRef &ref, unsigned id, const ECBase::ECString &text)
{
    TemplateView view;
    Field *field = ref.GetTemplateView(&view)->FindFieldById(id);
    SetStringOffset(ref, field, text.c_str());
}

} // namespace Gff4

namespace GraphicsStructures
{
static inline void AddVectorParameter(ECBase::ECDynArray<ECBase::ECString> &names,
                                      ECBase::ECDynArray<VectorParameterArray *> &arrays, const ECBase::ECString &name,
                                      VectorParameterArray *values, const Math::VectorUA4f &value)
{
    values->push_back(value);
    names.push_back(name);
    arrays.push_back(values);
}

static inline bool AddArrayParameter(ECBase::ECDynArray<ECBase::ECString> &names,
                                     ECBase::ECDynArray<VectorParameterArray *> &arrays, const ECBase::ECString &name,
                                     VectorParameterArray *values)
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
        const ECBase::ECString &key = nodes.GetKey(pos);
        nodes.GetValue(pos).WriteXML(&stream, key);
    }

    stream << "</Morph>\n";
    return true;
}

} // namespace GraphicsStructures

// Defined inline in include/Gff4/FlatRef.h and emitted here.
// FUNCTION: 0x0056CC70 Gff4::FlatRef::SetStringField

// FUNCTION: 0x0056CE50
Gff4::FlatFile::~FlatFile()
{
}

namespace GraphicsStructures
{
// FUNCTION: 0x0056CEF0
void Morph::NodeInfo::Write(Gff4::FlatRef *ref, const ECBase::ECString &name, const NodeTemplates &templates)
{
    ref->SetStringField(Gff4::FieldId::Name, &name);
    // SetVector4Field copies 16 aligned bytes. CopyXYZ writes only x, y and z.
    Math::Vector4f position;
    position.CopyXYZ(&translation.x);
    {
        Gff4::TemplateView view;
        ref->SetVector4Field(ref->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::Position), &position.x);
        unsigned int zero = 0u;
        ref->SetDwordField(ref->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::MeshStreamVertexCount), &zero);
        if (vertexStream && hasVertexDeltas)
        {
            VertexElement *element = vertexDeclaration;
            while (element->stream != -1)
            {
                if (element->type == D3DDECLTYPE_FLOAT4 && element->usage == D3DDECLUSAGE_POSITION &&
                    element->usageIndex == 0)
                {
                    unsigned int stride = GetVertexStride(element);
                    void *data = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->LockBuffer(
                        vertexStream, 0, vertexCount * stride, 2);
                    if (data)
                    {
                        unsigned int offset = ref->file->AppendArray(vertexCount * stride / sizeof(float), data);
                        ref->SetOffsetField(
                            ref->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::MeshStreamVertexData), offset);
                        ref->SetDwordField(
                            ref->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::MeshStreamVertexCount),
                            &vertexCount);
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
    const Map<unsigned, Math::VectorUA4f> &vectors = material->vector4Defaults;
    const Map<unsigned, VectorParameterArray> &arrays = material->vector4ArrayDefaults;
    const TextureParameterMap &textures = material->textureDefaults;
    if (!floats.entries.size() && !arrays.entries.size() && !vectors.entries.size() && !textures.entries.size())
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
        Map<unsigned, float>::ConstIterator it;
        floats.Begin(it);
        while (it.valid)
        {
            ECBase::ECString parameterName(*(names->GetName(floats.Key(it))));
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
        Map<unsigned, Math::VectorUA4f>::ConstIterator it;
        vectors.Begin(it);
        while (it.valid)
        {
            ECBase::ECString parameterName(*names->GetName(vectors.Key(it)));
            Math::VectorUA4f *value = material->FindVector4Parameter(&parameterName);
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
        Map<unsigned, VectorParameterArray>::ConstIterator it;
        arrays.Begin(it);
        while (it.valid)
        {
            ECBase::ECString parameterName(*names->GetName(arrays.Key(it)));
            VectorParameterArray *values = material->FindVector4ArrayParameter(&parameterName);
            if (AddArrayParameter(vectorNames, vectorValues, parameterName, values))
                ownsVectorArray.push_back(0u);
            arrays.Next(it);
        }
    }
    {
        TextureParameterMap::ConstIterator it;
        textures.Begin(it);
        while (it.valid)
        {
            ECBase::ECString parameterName(*names->GetName(textures.Key(it)));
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
            textures.Next(it);
        }
    }
    unsigned offset = AllocateList(*ref, templates.factor, floatValues.size());
    ref->SetOffsetField(FindFieldInView(*ref, Gff4::FieldId::MorphFloatParam), offset);
    Gff4::FlatListRef list;
    GetList(*ref, list, offset);
    for (unsigned i = 0; i < floatValues.size(); ++i)
    {
        Gff4::FlatRef item;
        Gff4::TemplateView view;
        list.GetElement(item, i, view);
        StringField(item, Gff4::FieldId::Name, floatNames[i]);
        const float *factor = floatValues[i];
        item.SetFloatField(FindFieldInView(item, Gff4::FieldId::MorphFloatParamValue), factor);
    }
    offset = AllocateList(*ref, templates.position, textureValues.size());
    ref->SetOffsetField(FindFieldInView(*ref, Gff4::FieldId::MorphTextureParam), offset);
    {
        Gff4::FlatListRef temp;
        list = *GetList(*ref, temp, offset);
    }
    for (unsigned i = 0; i < textureValues.size(); ++i)
    {
        Gff4::FlatRef item;
        Gff4::TemplateView view;
        list.GetElement(item, i, view);
        StringField(item, Gff4::FieldId::Name, textureNames[i]);
        StringField(item, Gff4::FieldId::MorphTextureName, textureValues[i]);
    }
    offset = AllocateList(*ref, templates.vector, vectorValues.size());
    ref->SetOffsetField(FindFieldInView(*ref, Gff4::FieldId::MorphVector4fParam), offset);
    {
        Gff4::FlatListRef temp;
        list = *GetList(*ref, temp, offset);
    }
    for (unsigned i = 0; i < vectorValues.size(); ++i)
    {
        Gff4::FlatRef item;
        Gff4::TemplateView view;
        list.GetElement(item, i, view);
        StringField(item, Gff4::FieldId::Name, vectorNames[i]);
        Math::Point4f *buffer = new Math::Point4f[vectorValues[i]->InlineSize()];
        for (unsigned j = 0; j < vectorValues[i]->InlineSize(); ++j)
        {
            const Math::VectorUA4f value = (*vectorValues[i])[j];
            buffer[j].x = value.x;
            buffer[j].y = value.y;
            buffer[j].z = value.z;
            buffer[j].w = value.w;
        }
        unsigned blob = item.file->AddBlob16(vectorValues[i]->InlineSize(), buffer);
        item.SetOffsetField(FindFieldInView(item, Gff4::FieldId::Vector4fList), blob);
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

// FUNCTION: 0x0056DE00 ECBase::ECHashMap<ECBase::ECString, ECBase::ECDynArray<Math::VectorUA4f> >::ECHashMap

// FUNCTION: 0x0056DE80 ECBase::ECHashMap<ECBase::ECString, ECBase::ECDynArray<Math::VectorUA4f> >::~ECHashMap

// FUNCTION: 0x0056DFF0 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,std::pair<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>,ECBase::ECHashMap<ECBase::ECString,GraphicsStructures::Morph::TargetNode>>>>::_Hash
// FUNCTION: 0x0056E2F0 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,ECBase::ECDynArray<Math::VectorUA4f>,ECBase::ECHashParams<ECBase::ECString>,std::allocator<std::pair<ECBase::ECString const ,ECBase::ECDynArray<Math::VectorUA4f> > >,0> >::insert

// FUNCTION: 0x0056E940 ECBase::ECHashMap<ECBase::ECString, std::pair<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>, ECBase::ECHashMap<ECBase::ECString, GraphicsStructures::Morph::TargetNode> > >::ECHashMap
template TargetMap::ECHashMap(TargetEntry value);

// FUNCTION: 0x0056E9D0 ECBase::ECHashMap<ECBase::ECString, std::pair<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>, ECBase::ECHashMap<ECBase::ECString, GraphicsStructures::Morph::TargetNode> > >::~ECHashMap
template TargetMap::~ECHashMap();

// FUNCTION: 0x0056EA70 ECBase::ECHashMap<ECBase::ECString, ECBase::ECDynArray<Math::VectorUA4f> >::Insert

// FUNCTION: 0x0056EB00
GraphicsStructures::Morph::Morph(Graphics::GraphicsDriver *manager)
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
    targets.clear();
}

} // namespace GraphicsStructures

// FUNCTION: 0x0056EDF0 ECBase::ECHashMap<ECBase::ECString, ECBase::ECDynArray<Math::VectorUA4f> >::ECHashMap

// FUNCTION: 0x0056F010
int Gff4::FlatFile::AddSortedTemplate(const Template &def)
{
    return AddUniqueTemplate(templates, MakeSortedStruct(def));
}

// Defined inline in include/Gff4/FlatFile.h and emitted here.
// FUNCTION: 0x0056F0D0 Gff4::FlatFile::AddAlignedTemplate

namespace GraphicsStructures
{
// FUNCTION: 0x0056F1B0
Morph::NodeTemplates Morph::AddNodeTemplates(Gff4::FlatFile *flatFile)
{
    Gff4::Template position(0x6d727074);
    AddField(position, Gff4::FieldId::Name, 0xe);
    AddField(position, Gff4::FieldId::MorphTextureName, 0xe);
    unsigned int positionIndex = flatFile->AddAlignedTemplate(&position);

    Gff4::Template vector(0x6d727076);
    AddField(vector, Gff4::FieldId::Name, 0xe);
    AddField(vector, Gff4::FieldId::Vector4fList, 0x8000000c);
    unsigned int vectorIndex = flatFile->AddAlignedTemplate(&vector);

    Gff4::Template factor(0x6d727066);
    AddField(factor, Gff4::FieldId::Name, 0xe);
    AddField(factor, Gff4::FieldId::MorphFloatParamValue, 8);
    unsigned int factorIndex = flatFile->AddAlignedTemplate(&factor);

    Gff4::Template node(0x65646f6e);
    AddField(node, Gff4::FieldId::Name, 0xe);
    AddField(node, Gff4::FieldId::Position, 10);
    AddField(node, Gff4::FieldId::MeshStreamVertexData, 0x80000008);
    AddField(node, Gff4::FieldId::MeshStreamVertexCount, 4);
    AddField(node, Gff4::FieldId::MorphTextureParam, positionIndex | 0xc0000000);
    AddField(node, Gff4::FieldId::MorphVector4fParam, vectorIndex | 0xc0000000);
    AddField(node, Gff4::FieldId::MorphFloatParam, factorIndex | 0xc0000000);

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

static inline void SetListField(Gff4::FlatRef &root, unsigned int id, unsigned int offset)
{
    Gff4::TemplateView view;
    root.SetOffsetField(root.GetTemplateView(&view)->FindFieldById(id), offset);
}

static inline int AddListString(Gff4::FlatFile *file, const wchar_t *text)
{
    return file->AddString(&text);
}

static __forceinline void StoreListString(const Gff4::FlatBlockRef &list, unsigned int i, const ECBase::ECString &str)
{
    int value = AddListString(list.file, str.c_str());
    unsigned char *base = list.file->data.Begin();
    StoreStringIndex(base, list.offset, i, value);
}

// FUNCTION: 0x0056FA20
unsigned char Morph::Write(unsigned int platformTag, unsigned char **outData, unsigned int *outSize)
{
    if (name.empty())
        return false;
    Gff4::FlatFile file(0x50524f4d, 0x312e3056);
    NodeTemplates templates = AddNodeTemplates(&file);
    Gff4::Template def(0x70726f6d);
    AddField(def, Gff4::FieldId::Name, 14);
    AddField(def, Gff4::FieldId::MorphParts, 0x8000000e);
    AddField(def, Gff4::FieldId::MorphTintFileNames, 0x8000000e);
    AddField(def, Gff4::FieldId::MorphNodes, templates.node | 0xc0000000);
    file.SetRootTemplate(&def);
    Gff4::FlatRef root;
    file.GetRootRef(&root);
    root.SetStringField(Gff4::FieldId::Name, &name);

    unsigned int partOffset = AllocStringList(root.file, partNames.size());
    SetListField(root, Gff4::FieldId::MorphParts, partOffset);
    {
        Gff4::FlatListRef list;
        list.file = root.file;
        list.offset = partOffset;
        for (unsigned int i = 0; i < partNames.size(); ++i)
            list.SetStringElement(i, partNames[i].c_str());
    }

    unsigned int tintOffset = AllocStringList(root.file, tintFileNames.size());
    SetListField(root, Gff4::FieldId::MorphTintFileNames, tintOffset);
    {
        Gff4::FlatBlockRef list(root.file, tintOffset);
        for (unsigned int i = 0; i < tintFileNames.size(); ++i)
            StoreListString(list, i, tintFileNames[i]);
    }
    unsigned int nodeOffset = root.file->AllocStructArray(templates.node, nodes.size(), 0);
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
        const ECBase::ECString &key = nodes.GetKey(cursor);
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
        *outData = static_cast<unsigned char *>(::operator new(size));
        memcpy(*outData, image, size);
    }
    return true;
}

} // namespace GraphicsStructures

// FUNCTION: 0x0056FFF0 ECBase::ECHashMap<ECBase::ECString, std::pair<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>, ECBase::ECHashMap<ECBase::ECString, GraphicsStructures::Morph::TargetNode> > >::Insert
template bool TargetMap::Insert(const ECBase::ECString &key, const TargetEntry &value);

// FUNCTION: 0x00570080 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,ECBase::ECHashMap<ECBase::ECString,ECBase::ECDynArray<Math::VectorUA4f>>>>::_Hash

// FUNCTION: 0x005701A0
void GraphicsStructures::Morph::AddTargets(const GUI::HeadPreset *preset)
{
    for (unsigned int i = 0; i < preset->weights.size(); ++i)
    {
        const GUI::HeadPreset::ModelWeight &entry = preset->weights[i];
        if (entry.handle.IsValid())
        {
            const BlueprintHandle &handle = entry.handle;
            const ECBase::ECString &key = handle.Get()->name;
            bool exists = targets.HasKey(key);
            if (exists)
            {
                const ECBase::ECString &key2 = handle.Get()->name;
                if (targets.Find(key2)->first == handle)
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

// FUNCTION: 0x005703C0 ECBase::ECHashMap<ECBase::ECString, ECBase::ECHashMap<ECBase::ECString, ECBase::ECDynArray<Math::VectorUA4f> > >::ECHashMap
template NodeParameters::ECHashMap(ParameterMap value);

// FUNCTION: 0x00570450 ECBase::ECHashMap<ECBase::ECString, ECBase::ECHashMap<ECBase::ECString, ECBase::ECDynArray<Math::VectorUA4f> > >::~ECHashMap
template NodeParameters::~ECHashMap();

// FUNCTION: 0x00570AA0 ECBase::ECHashMap<ECBase::ECString, ECBase::ECHashMap<ECBase::ECString, ECBase::ECDynArray<Math::VectorUA4f> > >::Insert

// FUNCTION: 0x00AD5F10 `GraphicsStructures::Morph::ApplyMaterialParameters'::`47'::`dynamic atexit destructor for 's_nullTexture''

// FUNCTION: 0x00570B30
void GraphicsStructures::Morph::ApplyMaterialParameters(const GUI::HeadPreset *preset)
{
    NodeParameters values(ParameterMap(VectorParameterArray(0u)));

    for (unsigned i = 0; i < preset->values.size(); ++i)
    {
        const GUI::HeadPreset::MaterialValue &param = preset->values[i];
        NodeInfo &node = nodes[param.name];
        if (!node.material)
            node.material = new Graphics::MaterialObject(manager);
        if (param.component < 0)
        {
            node.material->SetFloatParameter(&param.value, param.weight);
        }
        else
        {
            if (!values.HasKey(param.name))
            {
                ParameterMap initial(VectorParameterArray(0u));
                values.Insert(param.name, initial);
            }
            if (!values.Find(param.name)->HasKey(param.value))
            {
                VectorParameterArray initial(0u);
                values.Find(param.name)->Insert(param.value, initial);
            }
            VectorParameterArray *array = values.Find(param.name)->Find(param.value);
            if (array->InlineSize() <= param.component / 4u)
                array->Resize(param.component / 4 + 1, Math::VectorUA4f::Zero());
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
        NodeInfo &node = nodes[param.material];
        if (!node.material)
            node.material = new Graphics::MaterialObject(manager);
        if (!values.HasKey(param.material))
        {
            ParameterMap initial(VectorParameterArray(0u));
            values.Insert(param.material, initial);
        }
        if (!FindParameter(values, param.material)->HasKey(param.parameter))
        {
            VectorParameterArray initial(0u);
            FindParameter(values, param.material)->Insert(param.parameter, initial);
        }
        VectorParameterArray *array = FindParameter(*FindParameter(values, param.material), param.parameter);
        if (array->InlineSize() <= param.component)
            array->Resize(param.component + 1, Math::VectorUA4f::Zero());
        (*array)[param.component] = param.vector;
    }

    NodeParameters::Cursor nodeCursor = values.First();
    while (nodeCursor.second)
    {
        NodeInfo &node = nodes[values.GetKey(nodeCursor)];
        ParameterMap &inner = values.GetValue(nodeCursor);
        ParameterMap::Cursor parameterCursor = inner.First();
        while (parameterCursor.second)
        {
            VectorParameterArray &array = inner.GetValue(parameterCursor);
            if (array.InlineSize() == 1)
                node.material->SetVector4Parameter(&inner.GetKey(parameterCursor), array[0]);
            else
                node.material->SetVector4ArrayParameter(&inner.GetKey(parameterCursor), &array);

            inner.Next(parameterCursor);
        }
        values.Next(nodeCursor);
    }

    for (unsigned i = 0; i < preset->textures.size(); ++i)
    {
        const GUI::HeadPreset::Texture &param = preset->textures[i];
        NodeInfo &node = nodes[param.part];
        if (!node.material)
            node.material = new Graphics::MaterialObject(manager);
        if (param.texture.empty())
        {
            static Multithreading::SynchSafePointer<Graphics::Texture> s_nullTexture(0);
            node.material->SetTextureParameter(&param.parameter, s_nullTexture);
        }
        else
            node.material->SetTextureParameterByName(&param.parameter, &param.texture);
    }
}
