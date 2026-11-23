#include "../../include/GraphicsStructures/MorphNodeXMLBuilder.h"
#include "../../include/GraphicsStructures/StreamDataXMLBuilder.h"

namespace std {
template<> vector<void*>::vector(size_type);
template<> void vector<void*>::_Tidy() throw();
template<> void vector<unsigned>::push_back(const unsigned&);
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::~basic_string();
template<> basic_string<wchar_t>& basic_string<wchar_t>::operator=(const basic_string<wchar_t>&);
}

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}
extern "C" int __cdecl _wcsicmp(const wchar_t*,const wchar_t*);
extern GraphicsStructures::StreamDataXMLBuilder* DAT_00c32358;
extern std::wstring g_morphNameAttribute;
void operator_delete(void*); void* operator_new(unsigned int);
template<class T> __forceinline T* ECBase::ECDynArray<T>::Lookup(unsigned int i) { if(i<size()) return &(*this)[i]; return (T*)&DAT_00c32358; }
// From src/Rendering/0x00588410_GraphicsStructures_MorphNodeXMLBuilder_MorphNodeXMLBuilder.cpp
// FUNCTION: 0x00588410
GraphicsStructures::MorphNodeXMLBuilder::~MorphNodeXMLBuilder()
{
    reinterpret_cast<ECBase::ECDynArray<void*>&>(list).DeleteAll(false);
}

// From src/Rendering/0x00588490_GraphicsStructures_MorphNodeXMLBuilder_EndChildElement.cpp
// FUNCTION: 0x00588490
bool GraphicsStructures::MorphNodeXMLBuilder::EndChildElement(const wchar_t* name, void* child, bool* done)
{
    if (_wcsicmp(name, L"Data") == 0) {
        StreamDataXMLBuilder* sb = child ? (StreamDataXMLBuilder*)((char*)child - 8) : 0;
        bool flag = sb->unk59;
        unsigned int obj = (unsigned int)sb;
        if (!flag && sb->HasSemantic()) {
            reinterpret_cast<std::vector<unsigned int>&>(list).push_back(obj);
            *done = false;
        } else {
            *done = true;
        }
        StreamDataXMLBuilder::ClearFullPrecisionPositions();
        return true;
    }
    if (_wcsicmp(name, L"Translation") == 0) {
        float pad50[16];
        __declspec(align(16)) float pad60[4];
        Vec4 t;
        t.x = 0.0f;
        t.y = 0.0f;
        t.z = 0.0f;
        float pad70[4];
        ((TransformBuilder*)child)->ApplyToMatrix(pad50, pad60, (float*)&t, pad70);
        nodeInfo.unk4 = t.x;
        nodeInfo.unk8 = t.y;
        nodeInfo.unkC = t.z;
        *done = true;
        return true;
    }
    if (_wcsicmp(name, L"MaterialObjectParameters") == 0) {
        nodeInfo.unk20 = *(int*)((char*)child + 0x10);
        *done = true;
        return true;
    }
    return false;
}

// From src/Rendering/0x005885B0_GraphicsStructures_MorphNodeXMLBuilder_EndElement.cpp
// FUNCTION: 0x005885B0
void GraphicsStructures::MorphNodeXMLBuilder::EndElement(const wchar_t* unused)
{
    if (list.size() == 0 || owner == 0) {
        flag64 = true;
        return;
    }
    unsigned int n = list.size();
    VertexElement* p = new VertexElement[n + 1];
    nodeInfo.elements = p;
    if (p == 0) {
        list.DeleteAll(false);
        nodeInfo.Release((int)owner);
        return;
    }
    nodeInfo.unk18 = list.At(0)[0]->vf30();
    int total = 0;
    unsigned int i = 0;
    for (; i < list.size(); ++i) {
        StreamDataXMLBuilder* s = *list.Lookup(i);
        if (s->vf30() != nodeInfo.unk18) {
            list.DeleteAll(false);
            nodeInfo.Release((int)owner);
            return;
        }
        nodeInfo.elements[i].stream = 0;
        nodeInfo.elements[i].unk4 = total;
        total += s->vf38();
        nodeInfo.elements[i].unk8 = s->vf20();
        nodeInfo.elements[i].usage = s->vf64();
        nodeInfo.elements[i].usageIndex = 0;
        nodeInfo.elements[i].unk14 = 0;
    }
    nodeInfo.elements[i].stream = -1;
    {
        int bytes = nodeInfo.unk18 * total;
        void* data = operator_new((unsigned int)bytes);
        if (data == 0) {
            list.DeleteAll(false);
            nodeInfo.Release((int)owner);
            return;
        }
        unsigned int j = 0;
        for (; j < list.size(); ++j) {
            StreamDataXMLBuilder* s = *list.Lookup(j);
            int k = 0;
            int cnt = s->vf30();
            if (0 < cnt) {
                int dst = 0;
                do {
                    int offset = s->vf38() * k;
                    memcpy((char*)data + nodeInfo.elements[j].unk4 + dst, (char*)s->GetColumnCount() + offset, s->vf38());
                    ++k;
                    dst += total;
                } while (k < s->vf30());
            }
        }
        nodeInfo.unk10 = owner->CreateVertexStream(data, (unsigned int)bytes, 2, 1, 0, 0);
        flag64 = true;
        operator_delete(data);
        list.DeleteAll(false);
        return;
    }
}

// From src/Rendering/0x005888A0_GraphicsStructures_MorphNodeXMLBuilder_MorphNodeXMLBuilder.cpp
// FUNCTION: 0x005888A0
GraphicsStructures::MorphNodeXMLBuilder::MorphNodeXMLBuilder(void* owner)
    : list(0)
{
    this->owner = (Graphics::GraphicsDriver*)owner;
    flag64 = false;
}

// From src/Rendering/0x005892C0_GraphicsStructures_MorphNodeXMLBuilder_StartChildElement.cpp
// FUNCTION: 0x005892C0
void* GraphicsStructures::MorphNodeXMLBuilder::StartChildElement(const wchar_t* name, void* attributeMap)
{
    XMLParser3000::XMLNodeBuilder* obj = 0;
    if (_wcsicmp(name, L"Data") == 0) {
        StreamDataXMLBuilder::SetFullPrecisionPositions(true);
        StreamDataXMLBuilder* b = new StreamDataXMLBuilder(attributeMap);
        if (b) obj = (XMLParser3000::XMLNodeBuilder*)((char*)b + 8);
        if (!obj) return 0;
        obj->ReadAttributes((stdext::hash_map<std::wstring, std::wstring>*)attributeMap);
        return obj;
    }
    if (_wcsicmp(name, L"Translation") == 0) {
        obj = new TransformBuilder(false, false);
        if (!obj) return 0;
        obj->ReadAttributes((stdext::hash_map<std::wstring, std::wstring>*)attributeMap);
    } else if (_wcsicmp(name, L"MaterialObjectParameters") == 0) {
        obj = new MaterialObjectInstancePropertiesBuilder(owner);
        if (!obj) return 0;
        obj->ReadAttributes((stdext::hash_map<std::wstring, std::wstring>*)attributeMap);
    }
    return obj;
}

// From src/Rendering/0x00589C90_GraphicsStructures_MorphNodeXMLBuilder_ReadAttributes.cpp
// FUNCTION: 0x00589C90
void GraphicsStructures::MorphNodeXMLBuilder::ReadAttributes(void* attributeMap)
{
    morphName = (*static_cast<stdext::hash_map<std::wstring, std::wstring>*>(attributeMap))[g_morphNameAttribute];
}
