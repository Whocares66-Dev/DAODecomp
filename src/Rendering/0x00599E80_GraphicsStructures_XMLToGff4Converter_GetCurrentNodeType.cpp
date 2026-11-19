// Candidate for 0x00599E80 GraphicsStructures::XMLToGff4Converter::GetCurrentNodeType. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template <class T>
struct vector {
    T* back();
};
}

namespace GraphicsStructures {
class XMLToGff4Converter {
public:
    int GetCurrentNodeType();
    int pad0[0x30];
    std::vector<int> nodeStack;
};
}

// FUNCTION: 0x00599E80
int GraphicsStructures::XMLToGff4Converter::GetCurrentNodeType()
{
    return *nodeStack.back();
}
