namespace Animation {
struct ClipContribution {
    int pad[5];
};
}

namespace ECBase {
struct DynArrayHeader {
    DynArrayHeader() {}
    ~DynArrayHeader();
};

template<class T> struct DynArrayPointers {
    int pad0;
    T* first;
    T* last;
    T* end;
    DynArrayPointers() {
        first = 0;
        last = 0;
        end = 0;
    }
};

template<class T> class ECDynArray : public DynArrayPointers<T> {
public:
    ECDynArray(unsigned int count);
    void FUN_0054B2A0(unsigned int count, T value);
    DynArrayHeader header;
};
}

// FUNCTION: 0x0054CAB0
ECBase::ECDynArray<Animation::ClipContribution>::ECDynArray(unsigned int count)
{
    if (count > 0) {
        FUN_0054B2A0(count, Animation::ClipContribution());
    }
}
