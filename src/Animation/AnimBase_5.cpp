#include "AnimBase/ClipEventsEntry.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include <map>

extern const unsigned DAT_00AF046C;

namespace Gff4 {
struct ListRef { void* data; void* image; unsigned size, type; };
__forceinline int ReadAt(unsigned offset, char* base) { void* off = (void*)offset; int __based(off)* value = (int __based(off)*)(unsigned)base; return *value; }
__forceinline ListRef ReadList(StructReader& sr, Field* fld) {
    ListRef r;
    int iv;
    if (fld && (iv = ReadAt((unsigned)fld->unk08, sr.dataPtr)) != -1) {
        r.type = (unsigned short)fld->typeWord;
        r.image = sr.image;
        r.data = (char*)sr.image + *(int*)((char*)sr.image + 0x18) + iv;
        r.size = sr.imageSize;
    } else {
        r.data = 0;
        r.image = 0;
        r.size = 0;
        r.type = -1;
    }
    return r;
}
}

template<class K, class V> class Map : public std::map<K, V> {
public:
    __declspec(noalias) V& FindValue(const K& key);
};

namespace AnimBase {
    typedef Map<int, ClipEventsEntry*> ClipEventMap;
    bool __stdcall CacheClipEvents(ClipEventMap* cache, const ECBase::ECString& clip, unsigned int hash);
}

// From src/Animation/0x00A385B0_AnimBase_ClipEventsEntry_ClipEventsEntry.cpp
// FUNCTION: 0x00A385B0
AnimBase::ClipEventsEntry::ClipEventsEntry(const ECBase::ECString& clipName, unsigned id)
    : listData(0), listImage(0), listImageSize(0), listType(0), animId(id), valid(0)
{
    resource = Resources::Find((void*)&(clipName + L".evt"), DAT_00AF046C);
    if (resource.resource) {
        unsigned size = resource.Size();
        Gff4::ImageView view;
        view.data = resource.Data();
        view.size = size;
        if (view.data && size > 0x1c && *(unsigned*)view.data == 0x20464647 && *((unsigned*)view.data + 1) == 0x302e3456) {
            Gff4::StructReader sr = view.GetRootStructReader();
            Gff4::Field* fld = sr.GetTemplateView().FindFieldById(0xfb4);
            Gff4::ListRef r = Gff4::ReadList(sr, fld);
            *(Gff4::ListRef*)&listData = r;
            if (listData) {
                valid = 1;
                unsigned idx = const_cast<ECBase::ECString&>(clipName).rfind(L".");
                unsigned count = clipName.size() - idx - 1;
                name = const_cast<ECBase::ECString&>(clipName).Right(count);
            }
        }
    }
}

// From src/Animation/0x00A60150_AnimBase_CacheClipEvents.cpp
// FUNCTION: 0x00A60150
bool __stdcall AnimBase::CacheClipEvents(ClipEventMap* cache, const ECBase::ECString& clip, unsigned int hash)
{
    bool ok = false;
    const unsigned int id = hash;
    if (id != 0) {
        ClipEventsEntry* entry = cache->FindValue(static_cast<int>(id));
        if (entry == 0)
            entry = new ClipEventsEntry(clip, id);
        if (entry != 0) {
            if (entry->resource.resource != 0) {
                std::pair<const int, ClipEventsEntry*> item(id, entry);
                ok = cache->insert(item).second;
            } else {
                delete entry;
            }
        }
    }
    return ok;
}
