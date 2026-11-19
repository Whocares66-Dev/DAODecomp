// Candidate for 0x00457B30 Renderer::AddClearedResource. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template <class T>
class vector {
public:
    void push_back(const T& value);
};
}

extern std::vector<unsigned int> g_autoClearResources;

namespace Renderer {
void AddClearedResource(void* effect);
}

// FUNCTION: 0x00457B30
void Renderer::AddClearedResource(void* effect)
{
    g_autoClearResources.push_back(*reinterpret_cast<const unsigned int*>(&effect));
}
