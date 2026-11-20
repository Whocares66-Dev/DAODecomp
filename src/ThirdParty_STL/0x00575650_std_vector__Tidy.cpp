#include <vector>

class Resources {
public:
    void Release();
};

struct Elem4 {
    int value;
    ~Elem4() { ((Resources*)this)->Release(); }
};

// FUNCTION: 0x00575650 std::vector<Elem4>::_Tidy
template class std::vector<Elem4>;
