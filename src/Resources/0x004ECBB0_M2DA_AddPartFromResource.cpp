#include <windows.h>
#include "G2DA.h"  // verified class header (tools/adopt.py)

namespace std {

    template<class T> class vector {
    public:
        void push_back(const T& value);
        int pad[3];
    };
}

void* __cdecl operator_new(unsigned int size);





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
