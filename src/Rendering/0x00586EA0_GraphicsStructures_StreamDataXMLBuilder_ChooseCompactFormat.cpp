// Candidate for 0x00586EA0 GraphicsStructures::StreamDataXMLBuilder::ChooseCompactFormat.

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
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void SetIndexType(int indexType);
    virtual int vf48();
    virtual void SetPrimitiveType(int primitiveType);
    virtual void vf50();
    virtual void* TakeVertexData();
    virtual unsigned int GetColumnCount();
    virtual void vf5C();
    virtual void AddDataSize(int bytes);
    virtual int vf64();
    virtual void SetLooping();
    virtual bool IsLooping();
    void ChooseCompactFormat();
    static char s_fullPrecisionPositions;
    int pad0[3];
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    char unk50;
    char unk51;
    char unk52;
    char unk53;
    int unk54;
    char unk58;
    char unk59;
    char unk5A;
    char unk5B;
    int unk5C;
    char unk60;
};
}

// FUNCTION: 0x00586EA0
void GraphicsStructures::StreamDataXMLBuilder::ChooseCompactFormat()
{
    if (unk60 == 0) {
        if (HasSemantic() == 1) {
            if (vf20() == 3) {
                if (vf64() != 0 || s_fullPrecisionPositions == 0) {
                    vf1C(0x10);
                }
                return;
            }
            if (vf20() == 1) {
                vf1C(0xf);
            }
        } else {
            if (vf48() == 1 && unk5C < 0x10000) {
                SetIndexType(0);
            }
        }
    }
}
