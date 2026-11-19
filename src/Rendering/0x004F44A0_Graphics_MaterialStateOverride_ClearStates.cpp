// Candidate for 0x004F44A0 Graphics::MaterialStateOverride::ClearStates. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class A, class B> struct pair { A first; B second; };
}

namespace Core {
struct Core {
    int unk0[4];
    template<class T> void VectorClear(int);
};
}

namespace Graphics {
class MaterialStateOverride {
public:
    int pad0;
    Core::Core stateList;
    void* builtForTechnique;
    void ClearStates();
};
}

// FUNCTION: 0x004F44A0
void Graphics::MaterialStateOverride::ClearStates()
{
    stateList.VectorClear<std::pair<int,int> >(0);
    builtForTechnique = 0;
}
