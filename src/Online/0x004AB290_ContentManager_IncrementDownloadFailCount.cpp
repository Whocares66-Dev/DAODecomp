class Stub {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    int* GetAddress_0xC();
};

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class PRCDownloadingContent {
public:
    char pad0[0x240];
    Stub field_0x240;
};

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& vec_at(unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T* At(unsigned i) {
        if (i < size()) {
            return &vec_at(i);
        }
        return &s_default;
    }
    static T s_default;
};
}

class ContentManager {
public:
    char pad0[0xa4];
    Stub field_0xA4;
    int FindDownloadingContent(void* contentId);
    int IncrementDownloadFailCount(void* contentId);
};

// FUNCTION: 0x004AB290
int ContentManager::IncrementDownloadFailCount(void* contentId)
{
    int result = 0;
    ECBase::ECDynArray<PRCDownloadingContent*>* arr = (ECBase::ECDynArray<PRCDownloadingContent*>*)field_0xA4.GetAddress_0xC();
    int idx = FindDownloadingContent(contentId);
    if (idx != -1) {
        int* counter = (*arr->At(idx))->field_0x240.GetAddress_0xC();
        *counter += 1;
        (*arr->At(idx))->field_0x240.unk9();
        result = ((SmartData::Attribute*)&(*arr->At(idx))->field_0x240)->Get();
    }
    field_0xA4.unk9();
    return result;
}
