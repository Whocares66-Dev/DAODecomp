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

template <> std::vector<ECBase::ECString>::~vector();
template <> __forceinline ECBase::ECDynArray<ECBase::ECString>::~ECDynArray()
{
}
template <> void ECBase::ECDynArray<ECBase::ECString>::Clear(bool);
template <> void MorphTargetTable::_Mylist::clear();
template <>
MorphTargetTable::_Myvec::iterator MorphTargetTable::_Myvec::erase(MorphTargetTable::_Myvec::iterator,
                                                                   MorphTargetTable::_Myvec::iterator);
template <>
void MorphTargetTable::_Myvec::_Insert_n(MorphTargetTable::_Myvec::iterator, MorphTargetTable::_Myvec::size_type,
                                         const MorphTargetTable::_Myvec::value_type &);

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
template <> __declspec(nothrow) void std::vector<Gff4::Field>::_Tidy();
template <> __forceinline ECBase::ECDynArray<Gff4::Field>::~ECDynArray()
{
}

#include "Gff4/FlatFile.h"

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

// A hash-map insertion copies the material name and the node into one map entry.
// FUNCTION: 0x005694B0 std::pair<ECBase::ECString,GraphicsStructures::Morph::NodeInfo>::pair
template std::pair<const ECBase::ECString, GraphicsStructures::Morph::NodeInfo>::pair(
    const std::pair<ECBase::ECString, GraphicsStructures::Morph::NodeInfo> &);

typedef StringMap<GraphicsStructures::Morph::NodeInfo, ECBase::ECString>::Map MorphNodeTable;
template __declspec(noinline) MorphNodeTable::hash_map(const key_compare &traits, const allocator_type &alloc);

// FUNCTION: 0x0056B040
template <>
StringMap<GraphicsStructures::Morph::NodeInfo, ECBase::ECString>::StringMap(GraphicsStructures::Morph::NodeInfo value)
    : map(MorphNodeTable::key_compare(), MorphNodeTable::allocator_type()), defaultValue(value)
{
}

namespace GraphicsStructures
{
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
