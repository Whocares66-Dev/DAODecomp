#include "AnimModelLods.h"
#include "Resources.h"

// out of line in the exe (0x004C3F90, the pool string's resize)
namespace std {
template<> void basic_string<wchar_t, char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::resize(size_type);
}

class LodManager {
public:
    static char* __cdecl LevelOrderRow(int row);
};

extern ECBase::ECString g_emptyString;

// FUNCTION: 0x00A67BE0
int AnimModelLods::ModelFileForLevel(ECBase::ECString* name, unsigned int level, ECBase::ECString* out)
{
    int result = -1;
    ECBase::ECDynArray<ECBase::ECString>* list = 0;
    if (level <= 3) {
        list = &owner->lodModelNames[level];
    }
    if (name->size() != 0 && !(list != 0 && list->Contains(*name))) {
        int* row = (int*)LodManager::LevelOrderRow(level);
        for (int id = 0; id < 4; id++) {
            ECBase::ECString::Format(out, L"%ls_%d.mmh", name->c_str(), row[id]);
            if (ECResMan::Manager()->HasResource(*out)) {
                result = row[id];
                break;
            }
        }
        if (result == -1) {
            ECBase::ECString::Format(out, L"%ls.mmh", name->c_str());
            if (!ECResMan::Manager()->HasResource(*out)) {
                ECBase::ECString::Format(out, L"%ls_0.mmh", name->c_str());
            }
            result = 0;
        }
        out->resize(out->size() - 4);
    } else {
        *out = g_emptyString;
    }
    return result;
}
