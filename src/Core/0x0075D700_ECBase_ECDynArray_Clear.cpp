#include <vector>

namespace ECBase {
struct Val {
    unsigned int v;
    Val();
    Val(const Val& o) : v(o.v) {}
    ~Val();
};

template<class T> class ECDynArray : public std::vector<Val> {
public:
    void Clear(bool release);
};
}

// FUNCTION: 0x0075D700
void ECBase::ECDynArray<unsigned int>::Clear(bool release)
{
    if (release) {
        erase(begin(), end());
        std::vector<Val>().swap(*this);
        return;
    }
    if (!empty()) {
        resize(0, Val());
    }
}
