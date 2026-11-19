struct Core {
    void* GetAddress_0xC();
};

namespace ECBase {
template<class T> struct ECDynArray : Core {
    int pad[4];
};
}

class Journal {
public:
    char pad0[0x16c];
    ECBase::ECDynArray<unsigned int> plotDestinations;
    int GetPlotDestinationCount();
};

// FUNCTION: 0x006EBB50
int Journal::GetPlotDestinationCount() {
    int* p = (int*)plotDestinations.GetAddress_0xC();
    if (p[1] == 0) {
        return 0;
    }
    return (p[2] - p[1]) >> 2;
}
