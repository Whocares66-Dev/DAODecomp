#include "EclipsePrivate/CContentRenderer.h"
#include <xtree>

namespace std {
template<class Key, class Value, class Compare, class Alloc, bool Multi>
struct _Tmap_traits : _Container_base {
    typedef Key key_type;
    typedef pair<const Key, Value> value_type;
    typedef Compare key_compare;
    typedef Alloc allocator_type;
    typedef value_type* _ITptr;
    typedef value_type& _IReft;
    class value_compare;
    enum { _Multi = Multi };
    Compare comp;
};

template<class Key, class Value, class Compare = less<Key>,
         class Alloc = allocator<pair<const Key, Value> > >
class map : public _Tree<_Tmap_traits<Key, Value, Compare, Alloc, false> > {
public:
    struct Cursor {
        iterator pos;
        bool valid;
        __forceinline Value const& ValueOr(Value const& fallback) const {
            return valid ? pos->second : fallback;
        }
    };
    Cursor find(Key const& name);
    __forceinline Cursor Begin() {
        Cursor cur;
        if (!empty()) {
            cur.pos = begin();
            cur.valid = true;
        } else cur.valid = false;
        return cur;
    }
    __forceinline void Next(Cursor& cur) {
        if (cur.valid) {
            ++cur.pos;
            if (cur.pos == end()) cur.valid = false;
        }
    }
};
}
#include <math.h>

namespace EclipsePrivate { struct CategoryData; }
typedef std::map<std::wstring, EclipsePrivate::CategoryData*> CategoryMap;

struct CategoryTable : CategoryMap {
    std::wstring emptyName;
    EclipsePrivate::CategoryData* nullCategory;
    __forceinline EclipsePrivate::CategoryData* const& Value(const Cursor& cur) const {
        return cur.valid ? cur.pos->second : nullCategory;
    }
};
extern CategoryTable g_audioCategoryTable;

namespace EclipsePrivate {
struct CategoryData {
    int unk0[8];
    float duckVolume;
    float unk24;
    float duckPitch;
    CategoryTable* children;

    __forceinline void Apply(const float* gain, const float* volume, const float* pitch) {
        if (gain && duckVolume > *gain) duckVolume = *gain;
        if (volume) unk24 = *volume;
        if (pitch && (float)fabs(duckPitch) < (float)fabs(*pitch)) duckPitch = *pitch;
    }
};
extern CategoryData* s_nullCategory;

class CContentRenderer_FMOD : public CContentRenderer {
public:
    virtual bool SetCategory(const std::wstring&, const float*, const float*, const float*);
};

// FUNCTION: 0x005C3A80
bool CContentRenderer_FMOD::SetCategory(const std::wstring& name, const float* gain, const float* volume, const float* pitch)
{
    if (name.empty()) {
        CategoryMap::Cursor cur = g_audioCategoryTable.Begin();
        while (cur.valid) {
            CategoryData* cat = cur.ValueOr(s_nullCategory);
            if (gain) cat->duckVolume = *gain;
            if (volume) cat->unk24 = *volume;
            if (pitch) cat->duckPitch = *pitch;
            g_audioCategoryTable.Next(cur);
        }
        return true;
    }
    CategoryMap::Cursor result;
    g_audioCategoryTable.find(name);
    result = g_audioCategoryTable.find(name);
    if (result.valid) {
        CategoryData* cat = result.pos->second;
        cat->Apply(gain, volume, pitch);
        if (cat->children) {
            CategoryMap::Cursor child = cat->children->Begin();
            while (child.valid) {
                CategoryData* value = cat->children->Value(child);
                value->Apply(gain, volume, pitch);
                cat->children->Next(child);
            }
        }
        return true;
    }
    return false;
}
}

