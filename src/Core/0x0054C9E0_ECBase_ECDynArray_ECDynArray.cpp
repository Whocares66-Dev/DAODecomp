#include <string.h>

namespace Animation {
struct BlendNode {
    BlendNode() { memset(this, 0, 0x30); }
    ~BlendNode() {}
    int pad[12];
};
}

namespace ECBase {
struct Hdr {
    Hdr() {}
    ~Hdr();
    int v;
};
template<class T> class ECDynArray {
public:
    ECDynArray(unsigned int count);
    void FUN_0054B1C0(unsigned int count, T value);
    int pad0;
    T* first;
    T* last;
    T* end;
    Hdr unk10;
};
}

// FUNCTION: 0x0054C9E0
template<> ECBase::ECDynArray<Animation::BlendNode>::ECDynArray(unsigned int count)
    : first(0), last(0), end(0)
{
    if (count > 0) {
        Animation::BlendNode value;
        FUN_0054B1C0(count, value);
    }
}
