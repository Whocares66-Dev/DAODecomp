#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
class Stub {
public:
    void* GetAddress_0xC();
};

class PRCDownloadingContent;
namespace ECBase {


template<class T> class ECDynArray {
public:
    int unk0; T* begin; T* end; T* cap; static T s_default;
    __forceinline unsigned size() const { return begin == 0 ? 0 : end - begin; }
    __forceinline T& element(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return begin[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return element(i);
        return s_default;
    }
};
}

class PRCDownloadingContent {
public:
    int pad0[0xe0 / 4];
    Stub field_0xE0;
};

class ContentManager {
public:
    int pad0[0xa4 / 4];
    Stub field_0xA4;
    int FindDownloadingContent(ECBase::ECString* contentId);
};

// FUNCTION: 0x004AACF0
int ContentManager::FindDownloadingContent(ECBase::ECString* contentId)
{
    int result = -1;
    int count;
    ECBase::ECDynArray<PRCDownloadingContent*>* arr = (ECBase::ECDynArray<PRCDownloadingContent*>*)field_0xA4.GetAddress_0xC();
    count = (arr->begin == 0) ? 0 : (arr->end - arr->begin);
    int i = 0;
    while (i < count) {
        PRCDownloadingContent** piVar4 = &(*arr)[i];
        if (((ECBase::ECString*)((PRCDownloadingContent*)*piVar4)->field_0xE0.GetAddress_0xC())->operator==(*contentId)) {
            result = i;
            break;
        }
        i = i + 1;
    }
    return result;
}

