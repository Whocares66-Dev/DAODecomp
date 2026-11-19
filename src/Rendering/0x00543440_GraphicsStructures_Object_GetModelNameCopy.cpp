// Candidate for 0x00543440 GraphicsStructures::Object::GetModelNameCopy.

namespace std {
struct wstring {
    void* wstring_copy(void* source);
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
    std::wstring* s = (std::wstring*)outName;
    s->wstring_copy((char*)v + 8);
    return outName;
}
