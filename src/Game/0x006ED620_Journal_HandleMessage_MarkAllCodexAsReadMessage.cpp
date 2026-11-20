// Candidate for 0x006ED620 Journal::HandleMessage_MarkAllCodexAsReadMessage.

class Stub {
public:
    void* GetAddress_0xC();
};

extern "C" void __cdecl _invalid_parameter_noinfo();

class CodexGroup {
public:
    void ClearUpdated();
};

namespace std {
template<class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned int size();
    int count() const { return first == 0 ? 0 : (int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < (unsigned int)count())) _invalid_parameter_noinfo();
        return *(first + n);
    }
};
}

namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < (unsigned int)this->count()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

struct AttrBool {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
};

class Journal {
public:
    char pad0[0xbc];
    int codexGroupsAttr[7];
    char pad1[0xf8 - 0xbc - 0x1c];
    AttrBool codexUpdated;
    bool HandleMessage_MarkAllCodexAsReadMessage(void* message);
};

// FUNCTION: 0x006ED620
bool Journal::HandleMessage_MarkAllCodexAsReadMessage(void* message)
{
    ECBase::ECDynArray<CodexGroup*>* v = (ECBase::ECDynArray<CodexGroup*>*)((Stub*)((char*)this + 0xbc))->GetAddress_0xC();
    unsigned int i = 0;
    if (v->size() > 0) {
        do {
            if ((*v)[i] != 0) {
                (*v)[i]->ClearUpdated();
            }
            i = i + 1;
        } while (i < v->size());
    }
    *(unsigned char*)((Stub*)&codexUpdated)->GetAddress_0xC() = 0;
    codexUpdated.slot9();
    return true;
}
