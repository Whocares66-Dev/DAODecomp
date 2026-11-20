// Constructs a vector of n elements: zeroes the three pointers, then resizes when n != 0.
struct Guard {
    Guard() {}
    ~Guard();
};

namespace Renderer {
class ShaderParameter;
}

namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void resize(unsigned int n);
    int pad0;
    T* first;
    T* last;
    T* end;
    Guard guard;
};
}

// FUNCTION: 0x0045A3B0
std::vector<Renderer::ShaderParameter>::vector(unsigned int n)
    : first(0), last(0), end(0)
{
    if (n > 0) {
        resize(n);
    }
}
