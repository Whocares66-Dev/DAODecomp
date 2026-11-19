namespace SmartData {
struct Attribute {
    int pad[4];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(int param);
    void FUN_00633920(int param);
    struct Storage {
        Storage() : first(0), last(0), end(0) {}
        ~Storage();
        T* first;
        T* last;
        T* end;
    };
    int pad0;
    Storage store;
};
}

// FUNCTION: 0x00633D90
ECBase::ECDynArray<SmartData::Attribute>::ECDynArray(int param)
{
    FUN_00633920(param);
}
