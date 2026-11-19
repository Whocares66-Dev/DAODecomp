namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
private:
    int pad[7];
};
}

class GraphicsStructures {
public:
    static void __cdecl SetNodeTreeFloatParameter(void* node, void* name, float value);
    static void __cdecl SetPointSize(void* object8, float size);
};

// FUNCTION: 0x00555DA0
void __cdecl GraphicsStructures::SetPointSize(void* object8, float size)
{
    std::wstring name("pointsize");
    int iVar2;
    if (object8 != 0) {
        iVar2 = (int)object8 - 8;
    } else {
        iVar2 = 0;
    }
    void* node = *(void**)(iVar2 + 0x58);
    SetNodeTreeFloatParameter(node, &name, size);
}
