extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring { public: int pad[7]; wstring& operator=(const wstring&); };
}
namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    int unk8;
    static T s_default;
    __forceinline unsigned size() const { if (first == 0) return 0; return unsigned(last-first); }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& At(unsigned i) { if (i < size()) return (*this)[i]; return s_default; }
};
}
namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    int pad0[0xfc/4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    int pad108[(0x158-0x108)/4];
    std::wstring materialName;
};
void __cdecl SetNodeTreeMaterialName(ObjectNodeBlueprint* node, const std::wstring& name);
// FUNCTION: 0x00555F40
void __cdecl SetNodeTreeMaterialName(ObjectNodeBlueprint* node, const std::wstring& name) {
    node->materialName = name;
    for (unsigned i = 0; i < node->children.size(); ++i)
        SetNodeTreeMaterialName(node->children.At(i), name);
}
}
