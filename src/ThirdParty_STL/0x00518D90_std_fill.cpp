#include <algorithm>

struct GFxValue {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    GFxValue& operator=(const GFxValue& other) {
        unk00 = other.unk00;
        unk08 = other.unk08;
        unk0C = other.unk0C;
        return *this;
    }
};

// FUNCTION: 0x00518D90 std::fill<GFxValue>
void* g_fill = (void*)(void(*)(GFxValue*, GFxValue*, const GFxValue&))&std::fill<GFxValue*, GFxValue>;
