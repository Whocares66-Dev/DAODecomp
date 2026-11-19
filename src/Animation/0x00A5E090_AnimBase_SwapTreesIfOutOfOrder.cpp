namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    int pad[2];
};
}

class Core {
public:
    template<class T> int VectorIndexOf(T* name);
    template<class T> T* VectorAtOrEmpty(int index);
};

class AnimBase {
public:
    char pad0[0x64];
    Core treeNames;
    char pad1[0xF4 - 0x65];
    int mutex[8];

    void SwapTreesIfOutOfOrder(std::wstring* param_1, std::wstring* param_2);
};

// FUNCTION: 0x00A5E090
void AnimBase::SwapTreesIfOutOfOrder(std::wstring* param_1, std::wstring* param_2)
{
    Multithreading::ScopedLock lock(mutex, true);
    int index = treeNames.VectorIndexOf(param_1);
    int index2 = treeNames.VectorIndexOf(param_2);
    if (index >= 0 && index2 >= 0 && index > index2) {
        *treeNames.VectorAtOrEmpty<std::wstring>(index2) = *param_1;
        *treeNames.VectorAtOrEmpty<std::wstring>(index) = *param_2;
    }
}
