// Constructs a vector of n elements: zeroes the three pointers, then resizes when n != 0.
struct Guard {
    Guard() {}
    ~Guard();
};

namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void resize(unsigned int n, unsigned int value);
    int pad0;
    T* first;
    T* last;
    T* end;
    Guard guard;
};
}

// FUNCTION: 0x0086CEA0
std::vector<unsigned int>::vector(unsigned int n)
    : first(0), last(0), end(0)
{
    unsigned int zero = 0;
    if (n > zero) {
        resize(n, zero);
    }
}
