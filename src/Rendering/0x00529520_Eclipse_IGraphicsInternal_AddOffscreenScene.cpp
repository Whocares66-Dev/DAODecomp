// Candidate for 0x00529520 Eclipse::IGraphicsInternal::AddOffscreenScene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T> struct vector {
    void push_back(const T& v);
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    int pad0[0x64 / 4];
    std::vector<unsigned int> offscreenScenes;
    void AddOffscreenScene(unsigned int value);
};
}

// FUNCTION: 0x00529520
void Eclipse::IGraphicsInternal::AddOffscreenScene(unsigned int value)
{
    offscreenScenes.push_back(value);
}
