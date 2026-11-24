#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
template<> std::basic_string<wchar_t>& std::basic_string<wchar_t>::operator=(const std::basic_string<wchar_t>&);


namespace Gff4 {
class BlockRef {
public:
    void SetInt32(unsigned int fieldId, void* value);
    void SetUInt32(unsigned int fieldId, void* value);
    void SetStringById(unsigned int id, void* value);
    void GetStructFieldRef(void* outBlockRef, unsigned int fieldId);
    BlockRef GetStructField(unsigned int id);
    void ResizeList(unsigned int count);
    void SetListElementString(int index, const std::wstring& str);
    void* a;
    int unk4[2];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    __forceinline unsigned Count() const { if (!first) return 0; else return (last-first); }
    static T s_default;
};
}

class CDataArrays {
public:
    CDataArrays();
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    void WriteToSave(void* resGff, unsigned int parentStruct, void* blockRef);
    int unk4[7];
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    virtual ~CScriptEvent();
    static void InitStaticOnce();
    void WriteToSave(void* handle);
    int type;
    unsigned creator;
    unsigned target;
    std::wstring ownScript;
    ECBase::ECDynArray<std::wstring>* resourceNames;
    ECBase::ECDynArray<void*>* attachedPointers;
};

// FUNCTION: 0x0069BF70
void CScriptEvent::WriteToSave(void* handle)
{
    Gff4::BlockRef* blk = (Gff4::BlockRef*)handle;
    Gff4::BlockRef local_40;

    blk->SetInt32(0x411e, &type);
    blk->SetUInt32(0x411f, &creator);
    blk->SetUInt32(0x4120, &target);
    blk->SetStringById(0x4122, &ownScript);
    blk->GetStructFieldRef(&local_40, 0x4123);
    if (local_40.a != 0 && resourceNames != 0) {
        ECBase::ECDynArray<std::wstring>* pEVar1 = (ECBase::ECDynArray<std::wstring>*)resourceNames;
        unsigned int count;
        count = pEVar1->Count();
        local_40.ResizeList(count);
        unsigned int index = 0;
        if (count > 0) {
            do {
                pEVar1 = (ECBase::ECDynArray<std::wstring>*)resourceNames;
                std::wstring* source;
                if (pEVar1->first == 0 || index >= pEVar1->Count()) {
                    source = &ECBase::ECDynArray<std::wstring>::s_default;
                } else {
                    source = *(std::wstring* volatile*)&pEVar1->first + index;
                }
                local_40.SetListElementString(index, std::wstring(*source));
                index = index + 1;
            } while (index < count);
        }
    }
    Gff4::BlockRef local_34 = blk->GetStructField(0x4121);
    CDataArrays::WriteToSave(0, 0, &local_34);
}



