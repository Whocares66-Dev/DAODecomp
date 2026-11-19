#include <windows.h>

extern "C" int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace GraphicsStructures {

class StreamDataXMLBuilder {
public:
    int pad0[25];   // 100 bytes
    StreamDataXMLBuilder(void* attributeMap);
    ~StreamDataXMLBuilder();
};

class StreamSubObject {
public:
    virtual void vf0();
    virtual void vf4(void* attrs);
};

class MeshChunkXMLBuilder {
public:
    int pad0[6];     // +0x00 .. +0x17
    void* meshChunk; // +0x18
    void* StartChildElement(const wchar_t* name, void* attrs);
};

}

// FUNCTION: 0x0057F410
void* GraphicsStructures::MeshChunkXMLBuilder::StartChildElement(const wchar_t* name, void* attrs)
{
    if (_wcsicmp(name, L"Data") == 0) {
        StreamDataXMLBuilder* b = new StreamDataXMLBuilder(attrs);
        StreamSubObject* sub = 0;
        if (b != 0) {
            sub = (StreamSubObject*)((char*)b + 8);
        }
        sub->vf4(attrs);
        return sub;
    }
    return 0;
}
