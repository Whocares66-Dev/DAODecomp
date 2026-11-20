// Candidate for 0x005B9250 SoundEventInstance::OnStop.

namespace std {
class wstring {
public:
    int pad[7];
};

template<class T> class vector {
public:
    static T s_default;
    int alloc;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& operator[](unsigned i) {
        if (first == 0 || i >= size()) return s_default;
        T** p = &first;
        return (*p)[i];
    }
};
}

namespace ECBase {
class ECString {
public:
    int pad[7];
};

template<class T> class ECDynArray {
public:
    static T s_default;
    int alloc;
    T* first;
    T* last;
    T* end;
    void Clear(bool release);
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& operator[](unsigned i) {
        if (first == 0 || i >= size()) return *(T*)&ECDynArray<ECString>::s_default;
        T* volatile* p = (T* volatile*)&first;
        return (*p)[i];
    }
};
}

class SoundDuck {
public:
    void OnStop();
};

class SoundManager {
public:
    static SoundManager* Get();
    bool SetCategoryPaused(const std::wstring& categoryName, bool paused);
};

class SoundEventInstance {
public:
    char pad0[0x78];
    std::vector<SoundDuck*> ducks;
    ECBase::ECDynArray<std::wstring> pauseCategories;

    void OnStop();
};

// FUNCTION: 0x005B9250
void SoundEventInstance::OnStop()
{
    unsigned n = ducks.size();
    for (unsigned i = 0; i < n; ++i)
        ducks[i]->OnStop();
    unsigned m = pauseCategories.size();
    for (unsigned j = 0; j < m; ++j)
        SoundManager::Get()->SetCategoryPaused(pauseCategories[j], false);
    pauseCategories.Clear(false);
}
