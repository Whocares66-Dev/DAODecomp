#include <string.h>
#include "XMLParser3000/XMLNodeBuilder.h"
#include "GraphicsStructures/XMLBuilder.h"
#include "GraphicsStructures/VertexElement.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template <class T>
struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    T* end;
    void DeleteAll(bool deleteElements);
    T* At(unsigned int index);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T* Lookup(unsigned int i);
    __forceinline T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
};
}

namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver();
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
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void* CreateVertexStream(void* data, unsigned int size, int flags, int format, int a, int b);
};
}

namespace GraphicsStructures {

class StreamDataXMLBuilder : public XMLBuilder, public XMLParser3000::XMLNodeBuilder {
public:
    virtual ~StreamDataXMLBuilder();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual void Finish();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual int vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual int vf30();
    virtual void vf34();
    virtual int vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void* TakeVertexData();
    virtual void* vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual int vf64();
};

namespace Morph {
class NodeInfo {
public:
    virtual ~NodeInfo();
    float unk4, unk8, unkC;
    void* unk10;
    VertexElement* elements;
    int unk18;
    bool unk1C;
    int unk20;
    void Release(int releaseGpu);
};
}

class MorphNodeXMLBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    Morph::NodeInfo nodeInfo;              // +0x10
    int pad34[7];                         // +0x34, morphName storage
    ECBase::ECDynArray<StreamDataXMLBuilder*> list;  // +0x50
    Graphics::GraphicsDriver* owner;                     // +0x60
    bool flag64;                          // +0x64
    virtual void EndElement(const wchar_t* unused);
};

}

extern GraphicsStructures::StreamDataXMLBuilder* DAT_00c32358;
void operator_delete(void* p);
void* operator_new(unsigned int size);

template<class T>
__forceinline T* ECBase::ECDynArray<T>::Lookup(unsigned int i) {
    if (i < size()) return &(*this)[i];
    return (T*)&DAT_00c32358;
}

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
                    memcpy((char*)data + nodeInfo.elements[j].unk4 + dst, (char*)s->vf58() + offset, s->vf38());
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
