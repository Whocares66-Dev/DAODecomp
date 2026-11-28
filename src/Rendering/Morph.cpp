#include "GraphicsStructures/Morph.h"

#include "D3DDriver/D3DVertexStreamDriver.h"
#include "ECMemory/ECMemory.h"
#include "Gff4/Field.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialObject.h"
#include "WideStringStream.h"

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
        Graphics::IMemoryFootprint *footprint =
            reinterpret_cast<Graphics::IMemoryFootprint *>(reinterpret_cast<char *>(stream) + sizeof(General::Token));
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
    static_cast<volatile int &>(vertexCount) = 0;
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
