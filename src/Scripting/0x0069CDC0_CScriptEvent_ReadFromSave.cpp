#include <intrin.h>
// Candidate for 0x0069CDC0 CScriptEvent::ReadFromSave.

typedef unsigned int ObjectId;

void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace std {
class wstring {
public:
    ~wstring();
    void operator=(const wstring& other);
    int pad[7];
};

template<class T> class vector {
public:
    vector(unsigned int count);
    void resize(unsigned int count);
    T* first;
    T* last;
    int unk8;
    int unkC;
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    __forceinline unsigned size() const { return first ? (unsigned)(last - first) : 0; }
    __forceinline T& operator[](unsigned i) { if (i < size()) { _ReadWriteBarrier(); return first[i]; } return s_default; }
};
}

namespace Gff4 {
class BlockRef {
public:
    void* a;
    int pad[2];
    int GetRawDword(unsigned int fieldId, unsigned int* value);
    std::wstring GetStringById(unsigned int id, void* defaultValue);
    void GetStructField(void* out, unsigned int id);
    unsigned int GetListCount();
    std::wstring GetListElementString(int index);
    void* GetStructFieldRef(void* out, unsigned int fieldId);
};
}

class CDataArrays {
public:
    CDataArrays();
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int unk4[7];
    void ReadFromSave(void* resGff, unsigned int parentStruct, void* blockRef);
};

class CScriptEvent : public CDataArrays {
public:
    int ReadFromSave(void* reader);
    int type;
    unsigned creator;
    unsigned target;
    std::wstring ownScript;
    ECBase::ECDynArray<std::wstring>* resourceNames;
    void* attachedPointers;
};

// FUNCTION: 0x0069CDC0
int CScriptEvent::ReadFromSave(void* readerPtr)
{
    Gff4::BlockRef* reader = (Gff4::BlockRef*)readerPtr;
    {
        unsigned v = type;
        type = reader->GetRawDword(0x411e, &v);
    }
    creator = reader->GetRawDword(0x411f, &creator);
    target = reader->GetRawDword(0x4120, &target);
    {
        ownScript = reader->GetStringById(0x4122, &ownScript);
    }
    Gff4::BlockRef list;
    reader->GetStructFieldRef(&list, 0x4123);

    if (list.a != 0) {
        unsigned int count = list.GetListCount();
        if (count > 0) {
            std::vector<std::wstring>* vec = new std::vector<std::wstring>(0);
            resourceNames = (ECBase::ECDynArray<std::wstring>*)vec;
            vec->resize(count);
            for (unsigned int i = 0; i < count; ++i) {
                (*resourceNames)[i] = list.GetListElementString(i);
            }
        }
    }
    Gff4::BlockRef sf;
    reader->GetStructField(&sf, 0x4121);
    CDataArrays::ReadFromSave(0, 0, &sf);
    return true;
}



