// The original translation unit of the object 0x005890F0..0x005895D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/MorphBuilderXML.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/MorphPartXMLBuilder.h"
#include "GraphicsStructures/MorphNodeXMLBuilder.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECStringHashParams.h"
#include "Resources.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"

extern "C" int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

typedef stdext::hash_map<ECBase::ECString, GraphicsStructures::Morph::NodeInfo> MorphNodeMap;

template <> GraphicsStructures::Morph::NodeInfo &MorphNodeMap::operator[](const ECBase::ECString &);

ECBase::ECString g_morphNameAttribute(L"Name");

ECBase::ECString g_morphBuilderMorExtension(L".mor");

// Kept first. MorphNodeXMLBuilder::ReadNode (0x00588A60) passes VertexElement's constructor to the array-new helper,
// and VC8 orders two of its loads by that constructor's declaration number: it has to be 24..63 modulo 64. With nothing
// before this line it is always 32, whatever the other headers declare.
#include "GraphicsStructures/VertexElement.h"
#include "Graphics/MaterialObject.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "dao_vc8_intrin.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#include "GraphicsStructures/TransformBuilder.h"
#include <ctype.h>
#include "WideStringStream.h"
#include <stddef.h>

extern "C" int __cdecl _wcsicmp(const wchar_t *, const wchar_t *);

extern GraphicsStructures::StreamDataXMLBuilder *DAT_00c32358;

extern ECBase::ECString g_morphNameAttribute;

__forceinline void StoreVector(float *out, const float &x, const float &y, const float &z)
{
    __declspec(align(16)) Math::Vector4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    *(__m128 *)out = *(__m128 *)&v;
}

// out of line in the exe (0x004D29A0)
template __declspec(noinline) std::wistream &std::wistream::get(wchar_t &ch);

namespace
{
typedef GraphicsStructures::TransformBuilder StdLayoutClass0;

typedef char StdOffset0_TransformBuilder_data[offsetof(StdLayoutClass0, TransformBuilder_data) == 0x10 ? 1 : -1];

typedef char StdOffset0_flagA[offsetof(StdLayoutClass0, flagA) == 0x20 ? 1 : -1];

typedef char StdOffset0_flagB[offsetof(StdLayoutClass0, flagB) == 0x21 ? 1 : -1];

typedef char StdOffset0_pad_0022[offsetof(StdLayoutClass0, pad_0022) == 0x22 ? 1 : -1];

typedef char StdOffset0_rot[offsetof(StdLayoutClass0, rot) == 0x70 ? 1 : -1];

typedef char StdOffset0_vec[offsetof(StdLayoutClass0, vec) == 0x80 ? 1 : -1];

} // namespace

// From
// src/Rendering/0x005890F0_GraphicsStructures_MorphBuilderXML_StartChildElement.cpp
// FUNCTION: 0x005890F0
void *GraphicsStructures::MorphBuilderXML::StartChildElement(const wchar_t *name, void *attributeMap)
{
    if (_wcsicmp(name, L"Morph") == 0)
    {
        if (unk18 == 0)
        {
            unk18 = 1;
            ReadAttributes(attributeMap);
            return this;
        }
    }
    else if (_wcsicmp(name, L"Part") == 0)
    {
        if (unk18 == 1)
        {
            XMLParser3000::XMLNodeBuilder *p = new MorphPartXMLBuilder();
            p->ReadAttributes(attributeMap);
            p->ReadAttributes(attributeMap);
            return p;
        }
    }
    else if (_wcsicmp(name, L"TintFile") == 0)
    {
        if (unk18 == 1)
        {
            XMLParser3000::XMLNodeBuilder *p = new MorphPartXMLBuilder();
            p->ReadAttributes(attributeMap);
            p->ReadAttributes(attributeMap);
            return p;
        }
    }
    else if (_wcsicmp(name, L"MeshHierarchy") == 0 && unk18 == 1)
    {
        MorphNodeXMLBuilder *p = new MorphNodeXMLBuilder(owner);
        if (p == 0)
        {
            unk18 = 3;
            delete morph;
            morph = 0;
        }
        else
        {
            p->ReadAttributes(attributeMap);
            return p;
        }
    }
    return 0;
}

namespace GraphicsStructures
{

// These two inlined calls preserve VC8's string-temporary layout and push_back
// argument order in both name-list loops.

} // namespace GraphicsStructures

// Keep the standalone getter visible so VC8 can reuse the fallback slot between fields.
inline __declspec(noinline) void *Gff4::StructReader::ReadStringPtr(void *field, void *fallback)
{
    if (field)
    {
        unsigned int imageWords[2];
        Gff4::ImageHeader *header = reinterpret_cast<Gff4::ImageHeader *>(*GetQword_0x0(imageWords));
        char *base = reinterpret_cast<char *>(header) + header->dataBase;
        return Gff4::ReadStringPtrAt(base, (dataPtr + static_cast<Gff4::Field *>(field)->offset) - base);
    }
    return *static_cast<void **>(fallback);
}

template <> inline ECBase::ECDynArray<Math::VectorUA4f>::~ECDynArray()
{
}

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements);

}

// From
// src/Rendering/0x005892C0_GraphicsStructures_MorphNodeXMLBuilder_StartChildElement.cpp
// FUNCTION: 0x005892C0
void *GraphicsStructures::MorphNodeXMLBuilder::StartChildElement(const wchar_t *name, void *attributeMap)
{
    XMLParser3000::XMLNodeBuilder *obj = 0;
    if (_wcsicmp(name, L"Data") == 0)
    {
        StreamDataXMLBuilder::SetFullPrecisionPositions(true);
        StreamDataXMLBuilder *b = new StreamDataXMLBuilder(attributeMap);
        if (b)
            obj = b;
        if (!obj)
            return 0;
        obj->ReadAttributes((stdext::hash_map<std::wstring, std::wstring> *)attributeMap);
        return obj;
    }
    if (_wcsicmp(name, L"Translation") == 0)
    {
        obj = new TransformBuilder(false, false);
        if (!obj)
            return 0;
        obj->ReadAttributes((stdext::hash_map<std::wstring, std::wstring> *)attributeMap);
    }
    else if (_wcsicmp(name, L"MaterialObjectParameters") == 0)
    {
        obj = new MaterialObjectInstancePropertiesBuilder(owner);
        if (!obj)
            return 0;
        obj->ReadAttributes((stdext::hash_map<std::wstring, std::wstring> *)attributeMap);
    }
    return obj;
}

// From
// src/Rendering/0x00589440_GraphicsStructures_TransformBuilder_ParseFloatList.cpp
// FUNCTION: 0x00589440
void GraphicsStructures::TransformBuilder::ParseFloatList()
{
    WideStringStream ss;
    wchar_t ch;
    float v;
    const wchar_t *savedText = (const wchar_t *)XMLNodeBuilder_data.buffer;
    ss.stream.clear();
    ss.stream << savedText;
    for (;;)
    {
        int d = iswdigit(ss.Peek());
        while (!d && (wchar_t)ss.Peek() != L'.' && (wchar_t)ss.Peek() != L'-' && !ss.AtEnd())
        {
            ss.stream.get(ch);
            d = iswdigit(ss.Peek());
        }
        if (ss.AtEnd() == 1)
            break;
        ss.stream >> v;
        TransformBuilder_data.push_back(v);
    }
}
