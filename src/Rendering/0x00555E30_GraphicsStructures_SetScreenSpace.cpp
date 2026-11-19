namespace std {
struct wstring {
    int pad[7];
    wstring(const char* text);
    ~wstring();
};
}

class GraphicsStructures {
public:
    static void __cdecl SetNodeTreeFloatParameter(void* node, void* name, float value);
    static void __cdecl SetScreenSpace(void* object8, bool screenSpace);
};

// FUNCTION: 0x00555E30
void __cdecl GraphicsStructures::SetScreenSpace(void* object8, bool screenSpace)
{
    float value = screenSpace ? 1.0f : 0.0f;
    std::wstring name("screenspace");
    char* base = object8 ? (char*)object8 - 8 : 0;
    void* node = *(void**)(base + 0x58);
    SetNodeTreeFloatParameter(node, &name, value);
}
