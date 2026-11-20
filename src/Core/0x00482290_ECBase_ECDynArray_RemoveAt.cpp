void _invalid_parameter_noinfo();

namespace ECBase {
struct OnlineRec24 {
    int pad[9];
};

template<class T> class ECDynArray {
public:
    void FUN_004818D0(void* a, void* b, void* c, void* d, void* e);
    void RemoveAt(unsigned int index);
    int pad0;
    T* first;
    T* last;
    void CheckIter(T* p) {
        if (p > last || p < first) {
            _invalid_parameter_noinfo();
        }
    }
};
}

// FUNCTION: 0x00482290
void ECBase::ECDynArray<ECBase::OnlineRec24>::RemoveAt(unsigned int index)
{
    ECBase::OnlineRec24* begin = first;
    ECBase::OnlineRec24* e;
    ECBase::OnlineRec24* r;
    void* volatile loc[4];
    if (begin != 0 && index < (unsigned int)(last - first)) {
        if (begin > last) {
            _invalid_parameter_noinfo();
        }
        loc[1] = (void*)begin;
        ECBase::OnlineRec24* p = begin + index;
        CheckIter(p);
        e = p + 1;
        loc[0] = (void*)this;
        loc[1] = (void*)p;
        CheckIter(e);
        begin = first;
        if (begin > last) {
            _invalid_parameter_noinfo();
        }
        loc[3] = (void*)begin;
        r = begin + index;
        CheckIter(r);
        void* self2 = loc[0];
        FUN_004818D0((void*)&loc[2], this, r, self2, e);
    }
}
