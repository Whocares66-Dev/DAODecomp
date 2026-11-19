namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
private:
    char pad[0x1c];
};
}

class GraphicsStructures {
public:
    static const wchar_t* __cdecl GetPrimitiveMaterial(bool a, bool b, bool c);
    static void __cdecl AddNodeTreeRenderFlags(void* node, unsigned int flags);
    static void __cdecl SetNodeTreeMaterial(void* node, void* materialName);
    static void __cdecl SetPrimitiveMaterial(void* object8, bool wireframe, bool depthFlag);
};

extern unsigned char g_primitiveMaterialNoD;
extern float g_primitiveAlpha;

// FUNCTION: 0x00556330
void __cdecl GraphicsStructures::SetPrimitiveMaterial(void* object8, bool wireframe, bool depthFlag)
{
    static const double s_opaqueAlphaThreshold = 0.9999990000000025;
    std::wstring name(GraphicsStructures::GetPrimitiveMaterial(wireframe, depthFlag, false));
    int base;
    if (object8 != 0) {
        base = (int)object8 - 8;
    } else {
        base = 0;
    }
    GraphicsStructures::SetNodeTreeMaterial(*(void**)(base + 0x58), &name);
    unsigned int flags = 0;
    if (g_primitiveMaterialNoD == 0) {
        flags = 0x80;
    }
    if (g_primitiveAlpha < s_opaqueAlphaThreshold) {
        flags = flags | 0x40;
    }
    if (object8 != 0) {
        base = (int)object8 - 8;
    } else {
        base = 0;
    }
    void* node = *(void**)(base + 0x58);
    GraphicsStructures::AddNodeTreeRenderFlags(node, flags);
}
