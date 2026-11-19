namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

extern "C" int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace GraphicsStructures {

class MeshChunkXMLBuilder {
public:
    virtual ~MeshChunkXMLBuilder();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual void Finish();
    virtual void vf0C(const std::wstring& s);
    int pad0[5];     // +0x04 .. +0x17
    void* meshChunk; // +0x18
    int pad1[21];    // +0x1c .. +0x6f
    int optimizationMode; // +0x70
};

}

// FUNCTION: 0x0057F7F0
void GraphicsStructures::MeshChunkXMLBuilder::ReadAttributes(const wchar_t** attributes)
{
    for (int i = 0; attributes[i] != 0; i += 2) {
        const wchar_t** p = attributes + i;
        if (_wcsicmp(p[0], L"Name") == 0) {
            std::wstring s(p[1]);
            vf0C(s);
        } else if (_wcsicmp(p[0], L"optimize") == 0) {
            if (_wcsicmp(p[1], L"Indices") == 0) {
                optimizationMode = 1;
            } else if (_wcsicmp(p[1], L"All") == 0) {
                optimizationMode = 2;
            } else {
                _wcsicmp(p[1], L"None");
                optimizationMode = 0;
            }
        }
    }
}
