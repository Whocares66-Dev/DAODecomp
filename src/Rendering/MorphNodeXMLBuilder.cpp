#include "GraphicsStructures/MorphNodeXMLBuilder.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"

template <> ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder *>::ECDynArray(unsigned int);
template <> inline ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder *>::~ECDynArray()
{
}
template <> void std::vector<GraphicsStructures::StreamDataXMLBuilder *>::_Tidy() throw();
template <> void std::vector<unsigned int>::push_back(const unsigned int &);

extern "C" int __cdecl _wcsicmp(const wchar_t *, const wchar_t *);
extern GraphicsStructures::StreamDataXMLBuilder *DAT_00c32358;
extern std::wstring g_morphNameAttribute;

static __forceinline GraphicsStructures::StreamDataXMLBuilder **LookupStream(
    ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder *> &arr, unsigned int i)
{
    if (i < arr.InlineSize())
        return &arr.CheckedAt(i);
    return &DAT_00c32358;
}

// From
// src/Rendering/0x00588410_GraphicsStructures_MorphNodeXMLBuilder_MorphNodeXMLBuilder.cpp
// FUNCTION: 0x00588410
GraphicsStructures::MorphNodeXMLBuilder::~MorphNodeXMLBuilder()
{
    reinterpret_cast<ECBase::ECDynArray<void *> &>(list).DestroyAll(false);
}

// From
// src/Rendering/0x00588490_GraphicsStructures_MorphNodeXMLBuilder_EndChildElement.cpp
// FUNCTION: 0x00588490
bool GraphicsStructures::MorphNodeXMLBuilder::EndChildElement(const wchar_t *name, void *child, bool *done)
{
    if (_wcsicmp(name, L"Data") == 0)
    {
        StreamDataXMLBuilder *sb = child ? (StreamDataXMLBuilder *)((char *)child - 8) : 0;
        bool flag = sb->isEmpty;
        unsigned int obj = (unsigned int)sb;
        if (!flag && sb->HasSemantic())
        {
            reinterpret_cast<std::vector<unsigned int> &>(list).push_back(obj);
            *done = false;
        }
        else
        {
            *done = true;
        }
        StreamDataXMLBuilder::ClearFullPrecisionPositions();
        return true;
    }
    if (_wcsicmp(name, L"Translation") == 0)
    {
        float pad50[16];
        __declspec(align(16)) float pad60[4];
        Vec4 t;
        t.x = 0.0f;
        t.y = 0.0f;
        t.z = 0.0f;
        float pad70[4];
        ((TransformBuilder *)child)->ApplyToMatrix(pad50, pad60, (float *)&t, pad70);
        nodeInfo.translation.x = t.x;
        nodeInfo.translation.y = t.y;
        nodeInfo.translation.z = t.z;
        *done = true;
        return true;
    }
    if (_wcsicmp(name, L"MaterialObjectParameters") == 0)
    {
        nodeInfo.material = *(Graphics::MaterialObject **)((char *)child + 0x10);
        *done = true;
        return true;
    }
    return false;
}

// From
// src/Rendering/0x005885B0_GraphicsStructures_MorphNodeXMLBuilder_EndElement.cpp
// FUNCTION: 0x005885B0
void GraphicsStructures::MorphNodeXMLBuilder::EndElement(const wchar_t *unused)
{
    if (list.InlineSize() == 0 || owner == 0)
    {
        flag64 = true;
        return;
    }
    unsigned int n = list.InlineSize();
    VertexElement *p = new VertexElement[n + 1];
    nodeInfo.vertexDeclaration = p;
    if (p == 0)
    {
        list.DestroyAll(false);
        nodeInfo.Release(owner);
        return;
    }
    nodeInfo.vertexCount = (*(StreamDataXMLBuilder **)list.At(0))->GetElementCount();
    int total = 0;
    unsigned int i = 0;
    for (; i < list.InlineSize(); ++i)
    {
        StreamDataXMLBuilder *s = *LookupStream(list, i);
        if (s->GetElementCount() != nodeInfo.vertexCount)
        {
            list.DestroyAll(false);
            nodeInfo.Release(owner);
            return;
        }
        nodeInfo.vertexDeclaration[i].stream = 0;
        nodeInfo.vertexDeclaration[i].offset = total;
        total += s->GetStride();
        nodeInfo.vertexDeclaration[i].type = s->GetDataType();
        nodeInfo.vertexDeclaration[i].usage = s->GetUsage();
        nodeInfo.vertexDeclaration[i].usageIndex = 0;
        nodeInfo.vertexDeclaration[i].method = 0;
    }
    nodeInfo.vertexDeclaration[i].stream = -1;
    {
        int bytes = nodeInfo.vertexCount * total;
        void *data = ::operator new((unsigned int)bytes);
        if (data == 0)
        {
            list.DestroyAll(false);
            nodeInfo.Release(owner);
            return;
        }
        unsigned int j = 0;
        for (; j < list.InlineSize(); ++j)
        {
            StreamDataXMLBuilder *s = *LookupStream(list, j);
            int k = 0;
            int cnt = s->GetElementCount();
            if (0 < cnt)
            {
                int dst = 0;
                do
                {
                    int offset = s->GetStride() * k;
                    memcpy((char *)data + nodeInfo.vertexDeclaration[j].offset + dst,
                           (char *)s->GetColumnCount() + offset, s->GetStride());
                    ++k;
                    dst += total;
                } while (k < s->GetElementCount());
            }
        }
        static_cast<Graphics::VertexRenderStream *volatile &>(nodeInfo.vertexStream) =
            owner->CreateVertexStream(data, (unsigned int)bytes, 2, 1, false, false);
        flag64 = true;
        ::operator delete(data);
        list.DestroyAll(false);
        return;
    }
}

// From
// src/Rendering/0x005888A0_GraphicsStructures_MorphNodeXMLBuilder_MorphNodeXMLBuilder.cpp
// FUNCTION: 0x005888A0
GraphicsStructures::MorphNodeXMLBuilder::MorphNodeXMLBuilder(void *owner) : list(0)
{
    this->owner = (Graphics::GraphicsDriver *)owner;
    flag64 = false;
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
            obj = (XMLParser3000::XMLNodeBuilder *)((char *)b + 8);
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
// src/Rendering/0x00589C90_GraphicsStructures_MorphNodeXMLBuilder_ReadAttributes.cpp
// FUNCTION: 0x00589C90
void GraphicsStructures::MorphNodeXMLBuilder::ReadAttributes(void *attributeMap)
{
    morphName = (*static_cast<stdext::hash_map<std::wstring, ECBase::ECString> *>(attributeMap))[g_morphNameAttribute];
}
