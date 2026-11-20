#include <windows.h>

namespace std {
    class wstring {
    public:
        int pad[7];
    };
    template<class T> class vector {
    public:
        void push_back(const T& value);
        int pad[3];
    };
}

void* __cdecl operator_new(unsigned int size);

class C2DASource {
public:
    virtual ~C2DASource();
};

class G2DA : public C2DASource {
public:
    G2DA(const std::wstring& name);
    virtual ~G2DA();
    int pad[0x0c];
};

class M2DA : public C2DASource {
public:
    virtual ~M2DA();
    bool AddPart(void* g2da, bool reserveRows);
    bool AddPartFromResource(void* resource, bool reserveRows);
    __forceinline bool AddOwnedPart(G2DA* part, bool reserveRows) {
        G2DA* owned = part;
        if (owned) {
            if (AddPart(owned, reserveRows)) {
                unk30.push_back(part);
                return true;
            }
            delete owned;
        }
        return false;
    }

    int pad4[0x0b];
    std::vector<G2DA*> unk30;
};

// FUNCTION: 0x004ECBB0
bool M2DA::AddPartFromResource(void* resource, bool reserveRows) {
    std::wstring* name = (std::wstring*)resource;
    int length = name->pad[5];
    if (length != 0) {
        return AddOwnedPart(new G2DA(*name), reserveRows);
    }
    return false;
}
