extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + n);
    }
};
}

namespace ECResMan {
class ErfSource {
public:
    bool LoadDirectory();
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    void RemoveAt(unsigned int index);
    T& operator[](unsigned int i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

class AddInsManager {
public:
    void ClearAddInSeenFlags();
};

extern AddInsManager g_addInsManager;

class OnlineFeatures {
public:
    void UnlockPendingErfSources();
    bool UnlockErfSource(ECResMan::ErfSource* erfSource);
private:
    char pad0[0x6C90];
    ECBase::ECDynArray<ECResMan::ErfSource*> pending;
};

// FUNCTION: 0x004885D0
void OnlineFeatures::UnlockPendingErfSources()
{
    if (pending.size() != 0) {
        g_addInsManager.ClearAddInSeenFlags();
        for (unsigned int index = 0; index < pending.size(); index = index + 1) {
            ECResMan::ErfSource* src = pending[index];
            if (UnlockErfSource(src)) {
                pending.RemoveAt(index);
                index = index - 1;
                src->LoadDirectory();
            }
        }
    }
}
