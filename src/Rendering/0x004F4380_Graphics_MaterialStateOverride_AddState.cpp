// Candidate for 0x004F4380 Graphics::MaterialStateOverride::AddState.

namespace std {
template<class A, class B> struct pair { A first; B second; };
}

namespace Core {
struct Core {
    int unk0[4];
    template<class T> void VectorClear(int);
    template<class T> void push_back(const T& v);
};
}

namespace Graphics {
class MaterialStateOverride {
public:
    int pad0;
    Core::Core stateList;
    void* builtForTechnique;
    void AddState(int state, int value);
};
}

// FUNCTION: 0x004F4380
void Graphics::MaterialStateOverride::AddState(int state, int value)
{
    std::pair<int,int> p;
    p.first = state;
    p.second = value;
    stateList.push_back(p);
    builtForTechnique = 0;
}
