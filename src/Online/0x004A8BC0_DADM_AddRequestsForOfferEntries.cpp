extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& vec_at(unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& operator[](unsigned int i) {
        if (first == 0 || !(i < size()))
            return s_default;
        return vec_at(i);
    }
    T* first;
    T* last;
    static T s_default;
};
}

class DADM {
public:
    struct OfferEntry;
    bool AddOfferRequest(void* s1, void* s2, void* s3, void* s4, bool flag);
    void AddRequestsForOfferEntries();
    int pad0[0x1b0 / 4];
    ECBase::ECDynArray<OfferEntry*> offers;  // +0x1b0
};

// FUNCTION: 0x004A8BC0
void DADM::AddRequestsForOfferEntries()
{
    for (unsigned int i = 0; i < offers.size(); ++i) {
        OfferEntry* e = offers[i];
        if (e != 0)
            AddOfferRequest(e, (char*)e + 0x1c, (char*)e + 0x38, (char*)e + 0x54, true);
    }
}
