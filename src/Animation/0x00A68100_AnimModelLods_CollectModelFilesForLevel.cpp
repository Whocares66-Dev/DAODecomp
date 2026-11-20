#include <windows.h>

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    unsigned int size();
    void push_back(const T& v);
};
class wstring {
public:
    wchar_t buf[8];
    int pad0;
    unsigned int len;
    int pad1;
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString;
template<class T> class ECDynArray {
public:
    static char s_default[];
    void Clear(bool release);
};
}

struct Core {
    template<class T> void VectorClear(char c);
};

class AnimModelLods {
public:
    unsigned int ModelFileForLevel(const std::wstring* name, unsigned int level, std::wstring* out);
    void CollectModelFilesForLevel(void* modelNames, unsigned int level, void* outFileNames, void* outHashes);
};

// FUNCTION: 0x00A68100
void AnimModelLods::CollectModelFilesForLevel(void* modelNames, unsigned int level, void* outFileNames, void* outHashes)
{
    std::vector<unsigned int>* hashes = (std::vector<unsigned int>*)outHashes;
    std::vector<std::wstring>* names = (std::vector<std::wstring>*)modelNames;
    std::vector<std::wstring>* files = (std::vector<std::wstring>*)outFileNames;
    ((ECBase::ECDynArray<std::wstring>*)files)->Clear(false);
    ((Core*)hashes)->VectorClear<unsigned int>(0);
    std::wstring local;
    for (unsigned int i = 0; i < names->size(); ++i) {
        const std::wstring* p;
        if (names->first == 0 || i >= (unsigned int)(names->last - names->first)) {
            p = (std::wstring*)ECBase::ECDynArray<ECBase::ECString>::s_default;
        } else {
            p = &(*(std::wstring* volatile*)&names->first)[i];
        }
        unsigned int h = ModelFileForLevel(p, level, &local);
        if (local.len > 0) {
            files->push_back(local);
            hashes->push_back(h);
        }
    }
}
