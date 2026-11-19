namespace std {
struct wstring {
    wstring(const wstring& other);
    int pad[7];
};
}

namespace Stub {
struct Dword {
    int GetDword_0x0();
};
}

namespace GraphicsStructures {
class Object {
public:
    void* GetModelNameCopy(void* outName);
private:
    int pad0[0x40 / 4];
};
}

// FUNCTION: 0x00543440
void* GraphicsStructures::Object::GetModelNameCopy(void* outName)
{
    volatile int tmp = 0;
    int v = ((Stub::Dword*)((char*)this + 0x40))->GetDword_0x0();
    std::wstring* src = (std::wstring*)((char*)v + 8);
    ((std::wstring*)outName)->std::wstring::wstring(*src);
    return outName;
}
