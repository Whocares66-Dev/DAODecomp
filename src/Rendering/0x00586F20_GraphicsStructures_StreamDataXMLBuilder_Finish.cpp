#include <stdlib.h>

namespace GraphicsStructures {
class XMLBuilder {
public:
    virtual ~XMLBuilder();
    virtual void ReadAttributes(const wchar_t **attributes) = 0;
    virtual void Finish() = 0;
    int unk4;
};
}

namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(void* name, void* child, unsigned char* handled);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(const wchar_t* name);
};
}

namespace GraphicsStructures {
int __cdecl ParseVertexElement(unsigned char* out, int declType, const wchar_t* text);
int __cdecl ParseIndexList(const wchar_t* text, int indexType, void* out);
}

namespace D3DDriver {
unsigned int __cdecl GetVertexElementTypeSize(int type);
}

void* operator_new(unsigned int size);

namespace GraphicsStructures {
class StreamDataXMLBuilder : public GraphicsStructures::XMLBuilder, public XMLParser3000::XMLNodeBuilder {
public:
    virtual ~StreamDataXMLBuilder();
    virtual void ReadAttributes(const wchar_t **attributes);
    virtual void Finish();
    virtual void SetIsIndexData();
    virtual void SetHasSemantic();
    virtual void vf14();
    virtual bool HasSemantic();
    virtual void vf1C(int value);
    virtual int vf20();
    virtual void vf24();
    virtual void vf28(void* p);
    virtual void vf2C();
    virtual int vf30();
    virtual void vf34(int value);
    virtual void vf38();
    virtual int vf3C();
    virtual void vf40();
    virtual void SetIndexType(int indexType);
    virtual int vf48();
    virtual void SetPrimitiveType(int primitiveType);
    virtual void vf50();
    virtual void* TakeVertexData();
    virtual unsigned int GetColumnCount();
    virtual int vf5C();
    virtual void AddDataSize(int bytes);
    virtual int vf64();
    virtual void SetLooping();
    virtual bool IsLooping();
    void ChooseCompactFormat();
    int pad0[1];        // 0x0C
    int unk10;          // 0x10
    wchar_t* unk14;     // 0x14
    int pad1[(0x40 - 0x18) / 4];
    wchar_t* unk40;     // 0x40
    char pad2[0x59 - 0x44];
    char unk59;         // 0x59
};
}

// FUNCTION: 0x00586F20
void GraphicsStructures::StreamDataXMLBuilder::Finish()
{
    wchar_t* text = unk40;
    if ((unsigned int)unk10 > 0) {
        text = unk14;
    }
    int count;
    int stride;
    if (vf30() == 0 && vf3C() == 0) {
        unk59 = 1;
        return;
    }
    ChooseCompactFormat();
    if (GetColumnCount() == 0) {
        if (HasSemantic()) {
            stride = (int)D3DDriver::GetVertexElementTypeSize(vf20());
            vf34((int)stride);
            count = vf30();
            vf28(new unsigned char[count * stride]);
        } else {
            stride = vf48() ? 4 : 2;
            count = vf3C();
            vf28(new unsigned char[count * stride]);
        }
    }
    if (HasSemantic()) {
        int base = vf5C() + GetColumnCount();
        int n = ParseVertexElement((unsigned char*)text, vf20(), (wchar_t*)base);
        AddDataSize(n);
    } else {
        int base = vf5C() + GetColumnCount();
        int n = ParseIndexList(text, vf48(), (void*)base);
        AddDataSize(n);
    }
}
