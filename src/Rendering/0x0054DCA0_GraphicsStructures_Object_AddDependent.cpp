// Candidate for 0x0054DCA0 GraphicsStructures::Object::AddDependent. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T> struct vector {
    void push_back(const T& v);
};
}

namespace GraphicsStructures {
class Object {
public:
    void AddDependent(unsigned int dependency);
private:
    int pad0[0x264 / 4];
    std::vector<unsigned int> dependencies;
};
}

// FUNCTION: 0x0054DCA0
void GraphicsStructures::Object::AddDependent(unsigned int dependency)
{
    dependencies.push_back(dependency);
}
