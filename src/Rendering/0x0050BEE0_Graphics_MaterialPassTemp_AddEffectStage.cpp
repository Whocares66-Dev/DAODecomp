// Candidate for 0x0050BEE0 Graphics::MaterialPassTemp::AddEffectStage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    wstring& operator=(const wstring& other);
};

template<class T>
struct vector {
    void push_back(void* value);
};
}

namespace Graphics {
class MaterialPassTemp {
public:
    int pad0[0x31];              // 0x00..0xC3
    std::vector<std::wstring> effectStages; // 0xC4
    void AddEffectStage(void* id);
};
}

// FUNCTION: 0x0050BEE0
void Graphics::MaterialPassTemp::AddEffectStage(void* id)
{
    effectStages.push_back(id);
}
