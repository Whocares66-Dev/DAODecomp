namespace std {
struct wstring {
    int pad[7];
    wstring(const char* text);
    ~wstring();
};
}

class GraphicsStructures {
public:
    static void __cdecl SetNodeTreeParameter(void* node, void* name, void* value);
    static void __cdecl SetColor(void* object8, void* color);
};

// FUNCTION: 0x00556170
void __cdecl GraphicsStructures::SetColor(void* object8, void* color)
{
    std::wstring name("color");
    int iVar2 = (object8 != 0) ? (int)object8 + -8 : 0;
    SetNodeTreeParameter(*(void**)(iVar2 + 0x58), &name, color);
}
