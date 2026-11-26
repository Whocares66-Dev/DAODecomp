#include "OfferManager.h"

template<> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString&);

static __forceinline void ReplaceAllStr(ECBase::ECString& s, const ECBase::ECString& from, const ECBase::ECString& to)
{
    s.ReplaceAll(const_cast<ECBase::ECString*>(&from), const_cast<ECBase::ECString*>(&to));
}

// FUNCTION: 0x0049F830
void OfferManager::GetAddInUidsForModule(ECBase::ECString* moduleName, bool stripSpaces, std::vector<ECBase::ECString>* outNames)
{
    ECBase::ECString lowerModule = moduleName->ToLowerAscii();
    for (unsigned i = 0; i < addIns0.GetCount(); ++i) {
        if (addIns0[i].unk138 == 1 && addIns0[i].w54.ToLowerAscii() == lowerModule) {
            ECBase::ECString uid = addIns0[i].w38.ToLowerAscii();
            if (stripSpaces) {
                ReplaceAllStr(uid, " ", "");
            }
            if (uid.GetLength() != 0)
                outNames->push_back(uid);
        }
    }
}
