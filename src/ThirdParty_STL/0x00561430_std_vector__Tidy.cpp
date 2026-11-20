#include <vector>
#include <string>

struct Resources { void Release(); };
struct Elem36 {
    int unk0;
    int unk4;
    Resources res;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    ~Elem36() { res.Release(); }
};

// FUNCTION: 0x00561430 std::vector<Elem36>::_Tidy
template class std::vector<Elem36>;