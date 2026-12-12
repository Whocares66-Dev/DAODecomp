// The original translation unit of the object 0x0053AF00..0x0053BA00 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/VertexElementMasks.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/MeshChunk.h"

typedef ECBase::ECDynArray<unsigned int> StreamIndices;

// VC8 emits the vector cleanup and resize as separate functions for this
// element type.

template __declspec(noinline) void std::vector<StreamIndices>::resize(size_type);

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *);

VertexElement *__cdecl GroupVertexElementsByStream(VertexElement *, unsigned int);

} // namespace GraphicsStructures

// FUNCTION: 0x0053AF00
GraphicsStructures::VertexElement::VertexElement()
{
    stream = 0;
    offset = 0;
    type = -1;
    usage = -1;
    usageIndex = 0;
    method = 0;
}

// FUNCTION: 0x0053AF20
GraphicsStructures::VertexElement &GraphicsStructures::VertexElement::operator=(const VertexElement &source)
{
    if (this != &source)
    {
        stream = source.stream;
        offset = source.offset;
        type = source.type;
        usage = source.usage;
        usageIndex = source.usageIndex;
        method = source.method;
    }
    return *this;
}

static const unsigned int s_usageMask[14] = {1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192};

// FUNCTION: 0x0053AF50
bool __cdecl GraphicsStructures::GetVertexElementMasks(const VertexElement *elements, unsigned int *usageMask,
                                                       unsigned int *texcoordMask, unsigned char *colorMask)
{
    *usageMask = 0;
    *texcoordMask = 0;
    *colorMask = 0;
    if (elements == 0)
    {
        return false;
    }
    if (elements->stream == -1)
    {
        return true;
    }
    const VertexElement *p = elements;
    do
    {
        *usageMask = *usageMask | s_usageMask[p->usage];
        if (p->usage == 5)
        {
            *texcoordMask = *texcoordMask | (1u << p->usageIndex);
        }
        if (p->usage == 10)
        {
            *colorMask = (unsigned char)(*colorMask | (1 << p->usageIndex));
        }
        ++p;
    } while (p->stream != -1);
    return true;
}

// FUNCTION: 0x0053AFD0
__declspec(noinline) unsigned int __cdecl GraphicsStructures::CountVertexElements(const VertexElement *elements)
{
    if (elements == 0)
    {
        return 0;
    }
    unsigned int count = 0;
    const VertexElement *p = elements;
    while (p->stream != -1)
    {
        ++p;
        count++;
    }
    return count + 1;
}

// FUNCTION: 0x0053AFF0
unsigned int __cdecl GraphicsStructures::GetVertexStride(VertexElement *elements)
{
    unsigned int count = CountVertexElements(elements);
    unsigned int r;
    if (count == 0)
    {
        r = 0;
    }
    else
    {
        VertexElement *e = elements + (count - 2);
        r = e->offset;
        switch (e->type)
        {
        case 0:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
        case 0xb:
        case 0xd:
        case 0xe:
        case 0xf:
            r += 4;
            break;
        case 1:
        case 7:
        case 10:
        case 0xc:
        case 0x10:
            r += 8;
            break;
        case 2:
            r += 0xc;
            break;
        case 3:
            r += 0x10;
            break;
        default:
            r = 0;
        }
    }
    return r;
}

// FUNCTION: 0x0053B060 ECBase::ECDynArray<unsigned int>::ECDynArray<unsigned int>

// FUNCTION: 0x0053B5C0 std::vector<ECBase::ECDynArray<unsigned int> >::resize(unsigned int,ECBase::ECDynArray<unsigned int>)
// FUNCTION: 0x0053B6B0 ECBase::ECDynArray<ECBase::ECDynArray<unsigned int> >::ECDynArray
// FUNCTION: 0x0053B720 std::vector<ECBase::ECDynArray<unsigned int> >::resize(unsigned int)

// FUNCTION: 0x0053B750
GraphicsStructures::VertexElement *__cdecl GraphicsStructures::GroupVertexElementsByStream(VertexElement *elements,
                                                                                           unsigned int count)
{
    VertexElement *out = new VertexElement[count + 1];
    ECBase::ECDynArray<StreamIndices> groups(0);
    for (unsigned int i = 0; i < count; ++i)
    {
        unsigned int sz = groups.size();
        if (static_cast<unsigned int>(elements[i].stream) >= sz)
        {
            groups.resize(elements[i].stream + 1);
        }
        groups[elements[i].stream].push_back(i);
    }
    unsigned int outIndex = 0;
    unsigned int groupCount = groups.size();
    for (unsigned int g = 0; g < groupCount; ++g)
    {
        unsigned int n = groups[g].size();
        for (unsigned int j = 0; j < n; ++j)
        {
            out[outIndex++] = elements[groups[g][j]];
        }
    }
    out[count] = elements[count];
    delete[] elements;
    return out;
}
