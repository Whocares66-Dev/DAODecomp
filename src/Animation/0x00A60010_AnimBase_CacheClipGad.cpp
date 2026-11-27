#include "AnimBase.h"
#include "Map.h"
#include "Resources.h"
#include "Gff4/StructReader.h"

extern const unsigned int DAT_00AF046C;

// FUNCTION: 0x00A60010
bool __stdcall AnimBase::CacheClipGad(Map<int, AnimClip*>* cache, const ECBase::ECString& clip, unsigned int hash)
{
    bool ok = false;
    const unsigned int id = hash;
    if (id != 0) {
        AnimClip* entry = cache->FindValue(static_cast<int>(id));
        if (entry == 0) {
            Resources res = Resources::Find((void*)&(clip + L".gad"), DAT_00AF046C);
            if (res.resource != 0) {
                entry = new AnimClip(res, id);
            }
        }
        if (entry != 0) {
            if (static_cast<unsigned char>(reinterpret_cast<Gff4::StructReader*>(entry)->HasGff4Header()) != 0) {
                std::pair<const int, AnimClip*> item(id, entry);
                ok = cache->entries.insert(item).second;
            } else {
                delete entry;
            }
        }
    }
    return ok;
}
