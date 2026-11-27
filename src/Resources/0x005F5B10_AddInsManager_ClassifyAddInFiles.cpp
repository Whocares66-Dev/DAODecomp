#include "AddInsManager.h"
#include "CClientExoApp.h"
#include "SaveGame.h"
#include <utility>

typedef std::pair<ECBase::ECString, ECBase::ECString> AddInPair;

template<> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString& _Val);
template<> void std::vector<AddInPair>::_Tidy();

static __forceinline int AreAllClassified(unsigned pending, unsigned failed)
{
    return !(failed + pending);
}

// FUNCTION: 0x005F5B10
int AddInsManager::ClassifyAddInFiles(
    ECBase::ECDynArray<ECBase::ECString>* out1,
    ECBase::ECDynArray<ECBase::ECString>* out2,
    ECBase::ECDynArray<ECBase::ECString>* out3,
    ECBase::ECDynArray<ECBase::ECString>* out4)
{
    unsigned int i;
    out1->Clear(false);
    out2->Clear(false);
    out4->Clear(false);
    ECBase::ECDynArray<AddInPair> files(0);
    SaveGame* sg = g_clientExoApp->saveGame;
    sg->LoadAddInNames(&files);
    ECBase::ECString tmp;
    unsigned int count = files.InlineSize();
    for (i = 0; i < count; ++i) {
        ECBase::ECString name(files[i].first);
        AddInRecord rec;
        rec.w1c = name;
        if (!ContainsAddInRecord(rec)) {
            out1->push_back(files[i].second);
        } else {
            int idx = IndexOfAddInRecord(rec);
            if (!(*this)[idx].field15d) {
                out2->push_back(files[i].second);
                out3->push_back(files[i].first);
            }
            if ((*this)[idx].b15e && !(*this)[idx].b15f) {
                out4->push_back(files[i].second);
            }
        }
    }
    return AreAllClassified(out4->InlineSize(), out1->InlineSize() + out2->InlineSize());
}
