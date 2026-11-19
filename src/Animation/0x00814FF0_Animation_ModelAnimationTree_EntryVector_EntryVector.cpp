namespace Animation {
namespace ModelAnimationTree {

class Entry {
public:
    Entry(bool flag, float value);
    Entry(const Entry& other);
    ~Entry();
    char pad0[0x34];
};

}
}

namespace std {
template<class T>
struct vector {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    vector() { unk4 = 0; unk8 = 0; unkC = 0; }
    void resize(unsigned int n, T value);
    ~vector();
};
}

namespace Animation {
namespace ModelAnimationTree {

class EntryVector : public std::vector<Entry> {
public:
    EntryVector(unsigned int n);
};

// FUNCTION: 0x00814FF0
EntryVector::EntryVector(unsigned int n)
{
    unsigned int count = 0;
    if (n > count) {
        this->resize(n, Entry(false, 1.0f));
    }
}

}
}
