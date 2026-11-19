#include <wchar.h>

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
    virtual void vf14(int value);
    virtual bool HasSemantic();
    virtual void vf1C(int value);
    virtual int vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(int value);
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40(int value);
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
    virtual void vf70(int value);
    virtual int GetFrequency();
    virtual void SetInstanced();
    virtual bool IsInstanced();
    virtual void SetDword_0x5C(int value);
    virtual void vf84();
    void ChooseCompactFormat();
    int ParseDataType(const wchar_t* name);
    int ParseIndexFormat(const wchar_t* name);
    int ParsePrimitiveType(const wchar_t* name);
    int ParseUsage(const wchar_t* name);
    virtual void EndElement(const wchar_t* name);
    int pad0[13];
    int unk4;
};
}

// FUNCTION: 0x00587440
void GraphicsStructures::StreamDataXMLBuilder::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    if (attributes[i] == 0)
        return;
    const wchar_t **cur;
    do {
        cur = attributes + i;
        if (_wcsicmp(cur[0], L"Semantic") == 0) {
            if (_wcsicmp(cur[1], L"Indices") == 0) {
                SetIsIndexData();
            } else {
                int usage = ParseUsage(cur[1]);
                SetHasSemantic();
                vf14(usage);
            }
        } else if (_wcsicmp(cur[0], L"Type") == 0) {
            int v = ParseDataType(cur[1]);
            vf1C(v);
        } else if (_wcsicmp(cur[0], L"ElementCount") == 0) {
            int v = _wtoi(cur[1]);
            vf2C(v);
        } else if (_wcsicmp(cur[0], L"IndexCount") == 0) {
            int v = _wtoi(cur[1]);
            vf40(v);
        } else if (_wcsicmp(cur[0], L"IndexType") == 0) {
            int v = ParseIndexFormat(cur[1]);
            SetIndexType(v);
        } else if (_wcsicmp(cur[0], L"PrimitiveType") == 0) {
            int v = ParsePrimitiveType(cur[1]);
            SetPrimitiveType(v);
        } else if (_wcsicmp(cur[0], L"Looping") == 0) {
            SetLooping();
        } else if (_wcsicmp(cur[0], L"Instance") == 0) {
            SetInstanced();
        } else if (_wcsicmp(cur[0], L"Frequency") == 0) {
            int v = _wtoi(cur[1]);
            vf70(v);
        }
        i += 2;
    } while (attributes[i] != 0);
}
