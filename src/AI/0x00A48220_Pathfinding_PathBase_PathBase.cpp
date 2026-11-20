namespace ECMemory {
void operator_delete(void* p);
}

extern float DAT_00AE2E00;

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    vector() { first = 0; last = 0; end = 0; }
    void resize(unsigned int count, T value);
    __forceinline void _Tidy() {
        if (first) ECMemory::operator_delete(first);
        first = 0;
        last = 0;
        end = 0;
    }
    ~vector() { _Tidy(); }
};
}
namespace Pathfinding {

class PathBase {
public:
    bool flag0;
    bool flag1;
    char pad2[2];
    std::vector<void*> vecA;
    std::vector<void*> vecB;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    volatile float unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    float unk50;
    float unk54;
    float unk58;
    int unk5C;
    float unk60;
    float unk64;
    float unk68;
    PathBase();
    ~PathBase();
};
}

// FUNCTION: 0x00A48220
Pathfinding::PathBase::PathBase()
{
    unk50 = 0.0f;
    unk54 = 0.0f;
    unk58 = 0.0f;
    unk60 = 0.0f;
    unk64 = 0.0f;
    unk68 = 0.0f;
    double value = DAT_00AE2E00;
    flag0 = false;
    unk38 = (float)value;
    flag1 = false;
    unk30 = 0;
    unk34 = 0;
    unk2C = 0;
    unk28 = 0;
    unk40 = 0;
    unk3C = 0;
    unk24 = 0;
    unk48 = 0;
    vecA.resize(0, 0);
    vecB.resize(0, 0);
}
