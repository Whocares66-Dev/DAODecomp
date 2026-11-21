namespace std {
class wstring {
public:
    wchar_t buf[8];
    int unk10;
    int unk14;
    int unk18;
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    char FUN_004C0F10(const wstring& suffix, unsigned int n);
    void FUN_004C3F90(int pos);
};
}

namespace Multithreading {
class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};
}

class Core {
public:
    template<class T> int VectorIndexOf(const T* name);
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    char pad[0x90];
    void RemoveAt(unsigned int index);
    void InsertAt(const T* value, unsigned int index);
};
}

class AnimBase {
public:
    char pad0[0x64];
    ECBase::ECDynArray<std::wstring> treeNames;
    int mutex[8];

    void MoveTreeBefore(void* treeName, void* beforeName);
};

__forceinline void StripAnb(std::wstring& s)
{
    char has = s.FUN_004C0F10(L".anb", 4);
    if (has) s.FUN_004C3F90(s.unk14 - 4);
}

// FUNCTION: 0x00A60980
void AnimBase::MoveTreeBefore(void* treeName, void* beforeName)
{
    std::wstring treeCopy(*(const std::wstring*)treeName);
    StripAnb(treeCopy);
    std::wstring beforeCopy(*(const std::wstring*)beforeName);
    StripAnb(beforeCopy);
    Multithreading::ScopedLock lock(&mutex, true);
    int from = ((Core*)&treeNames)->VectorIndexOf<std::wstring>(&treeCopy);
    int to = ((Core*)&treeNames)->VectorIndexOf<std::wstring>(&beforeCopy);
    if (from >= 0 && to >= 0 && to < from) {
        treeNames.RemoveAt(from);
        treeNames.InsertAt(&treeCopy, to);
    }
}

