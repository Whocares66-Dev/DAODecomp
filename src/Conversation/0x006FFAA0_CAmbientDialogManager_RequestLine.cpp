#include "AmbientDialogEntry.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class K, class V>
struct ECHashMap {
    void* Find(const K* key);
};
}



class CAmbientDialogManager {
public:
    bool Arm(void* entry, int speakerId, int listenerId, void* line);
    bool PlayLine(void* entry);
    bool RequestLine(int key, int speakerId, int listenerId, void* line);

    int unk0;
    ECBase::ECHashMap<unsigned int, int> entries;
};

// FUNCTION: 0x006FFAA0
bool CAmbientDialogManager::RequestLine(int key, int speakerId, int listenerId, void* line)
{
    AmbientDialogEntry* entry = *(AmbientDialogEntry**)entries.Find((const unsigned int*)&key);
    if (entry == 0) {
        return false;
    }
    if (!Arm(entry, speakerId, listenerId, line)) {
        return false;
    }
    if (entry->IsReady()) {
        return PlayLine(entry);
    }
    return true;
}
