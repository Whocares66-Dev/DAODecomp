namespace GraphicsStructures {
struct ExportValue {
    int pad0[10];
    int unk28;
    int pad2[1];
    ExportValue() : unk28(4) {}
};
}

struct Guard {
    Guard() {}
    ~Guard();
};

namespace ECBase {
class ECDynArray {
public:
    ECDynArray(unsigned int count);
    void FUN_0054B0E0(unsigned int count, GraphicsStructures::ExportValue v);
    int pad0;
    GraphicsStructures::ExportValue* first;
    GraphicsStructures::ExportValue* last;
    GraphicsStructures::ExportValue* end;
    Guard guard;
};
}

// FUNCTION: 0x0054C8A0
ECBase::ECDynArray::ECDynArray(unsigned int count)
    : first(0), last(0), end(0)
{
    if (count > 0) {
        GraphicsStructures::ExportValue v;
        FUN_0054B0E0(count, v);
    }
}
