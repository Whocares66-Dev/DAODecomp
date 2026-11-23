// AddInItem's verified header uses its original compact STL declarations.
// Isolate those dependencies from the full STL used by ECString's header.
#include <string.h>
#include <stdlib.h>
#define std AddInStd
#define ECBase AddInECBase
#include "AddInItem.h"
#undef ECBase
#undef std
#include "ECBase/ECString.h"
#include <vector>
// Candidate for 0x004AAD80 ContentManager::CopyAddInItemToDownloadingContent.

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline unsigned Count() const { return this->size(); }
    __forceinline T& operator[](unsigned i) {
        if (i < Count()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

class AttrObj {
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
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void CopyFrom(void* src);
    unsigned* GetAddress_0xC();
};

typedef ECBase::ECDynArray<AddInItem> AddInArray;

class Stub {
public:
    AddInArray* ReturnThis();
};

class OnlineFeatures {
public:
    char pad0[0x6d1c];
    Stub* offerMgr;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class PRCDownloadingContent {
public:
    char pad0[0x68];
    AttrObj field_0x68;
    char pad1[0x88 - 0x6c];
    AttrObj field_0x88;
    char pad2[0xa8 - 0x8c];
    AttrObj field_0xA8;
    char pad3[0x128 - 0xac];
    AttrObj field_0x128;
    char pad4[0x150 - 0x12c];
    AttrObj field_0x150;
    char pad5[0x178 - 0x154];
    AttrObj field_0x178;
    char pad6[0x1a0 - 0x17c];
    AttrObj field_0x1A0;
    char pad7[0x1c8 - 0x1a4];
    AttrObj field_0x1C8;
    char pad8[0x1f0 - 0x1cc];
    AttrObj field_0x1F0;
    char pad9[0x218 - 0x1f4];
    AttrObj field_0x218;
};

class ContentManager {
public:
    bool CopyAddInItemToDownloadingContent(const ECBase::ECString& contentId, PRCDownloadingContent* content);
};

// FUNCTION: 0x004AAD80
bool ContentManager::CopyAddInItemToDownloadingContent(const ECBase::ECString& contentId, PRCDownloadingContent* content)
{
    PRCDownloadingContent* dc = content;
    bool found = false;
    OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
    if (f->offerMgr != 0) {
        AddInArray* arr = f->offerMgr->ReturnThis();
        if (arr != 0) {
            unsigned count = arr->size();
            unsigned i = 0;
            if (count > 0) {
                do {
                    AddInItem* item = &(*arr)[i];
                    ECBase::ECDynArray<AddInStd::pair<AddInStd::wstring, int> >& attrs =
                        *(ECBase::ECDynArray<AddInStd::pair<AddInStd::wstring, int> >*)&item->v1c0;
                    unsigned n = attrs.size();
                    unsigned j = 0;
                    if (n > 0) {
                        do {
                            AddInStd::pair<AddInStd::wstring, int>* a = &attrs[j];
                            if (*(ECBase::ECString*)&a->first == contentId) {
                                dc->field_0x128.CopyFrom((char*)item + 0x118);
                                dc->field_0x150.CopyFrom((char*)item);
                                dc->field_0x178.CopyFrom((char*)item + 0xc4);
                                dc->field_0x1A0.CopyFrom((char*)item + 0x168);
                                dc->field_0x1C8.CopyFrom((char*)item + 0xa8);
                                dc->field_0x1F0.CopyFrom((char*)item + 0x1c);
                                dc->field_0x88.CopyFrom((void*)(unsigned)(unsigned char)((char*)item)[0x141]);
                                dc->field_0x218.CopyFrom((char*)item + 0x184);
                                dc->field_0xA8.CopyFrom((char*)item + 0x8c);
                                unsigned* p = dc->field_0x68.GetAddress_0xC();
                                *p = *p | 1;
                                dc->field_0x68.unk9();
                                found = true;
                                break;
                            }
                            j = j + 1;
                        } while (j < (unsigned)n);
                    }
                    i = i + 1;
                } while (i < (unsigned)count);
            }
        }
    }
    return found;
}



