#include "ECBase/ECString.h"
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
class map : public _Tree<_Tmap_traits<Key, Value, Compare, Alloc, false> > {};
}

namespace std {
template<> basic_string<unsigned short>::basic_string();
template<> basic_string<unsigned short>::~basic_string();
template<> basic_string<unsigned short>& basic_string<unsigned short>::append(const basic_string<unsigned short>&);
}


struct CategoryData {
    int pad0[7];
    float volume;
    float duckVolume;
    int unk24;
    float duckPitch;
};

typedef std::map<std::wstring, CategoryData*> CategoryMap;
extern CategoryMap g_audioCategoryTable;

namespace EclipsePrivate {
extern std::wstring s_emptyCategoryName;
extern CategoryData* s_nullCategory;

struct CategoryIterator {
    CategoryMap::iterator pos;
    bool valid;

    __forceinline void Begin() {
        if (!g_audioCategoryTable.empty()) {
            pos = g_audioCategoryTable.begin();
            valid = true;
        } else {
            valid = false;
        }
    }
    __forceinline CategoryData* const& Value() const {
        return valid ? pos->second : s_nullCategory;
    }
    __forceinline const std::wstring& Name() const {
        return valid ? pos->first : s_emptyCategoryName;
    }
    __forceinline void Next() {
        if (valid) {
            ++pos;
            if (pos == g_audioCategoryTable.end())
                valid = false;
        }
    }
};

class CContentRenderer_FMOD : public CContentRenderer {
public:
    virtual void GetCategoryDebugText(void* output);
};

// FUNCTION: 0x005C3130
void CContentRenderer_FMOD::GetCategoryDebugText(void* output)
{
    std::basic_string<unsigned short>* out = static_cast<std::basic_string<unsigned short>*>(output);
    CategoryIterator iter;
    iter.Begin();
    while (iter.valid) {
        CategoryData* category = iter.Value();
        std::basic_string<unsigned short> line;
        const wchar_t* name = iter.Name().c_str();
        ECBase::ECString::Format(&line, (unsigned short*)L" Category: %s, vol = %2.2f, duckvol = %2.2f, duckPitch = %2.2f\n",
                                 name, category->volume, category->duckVolume, category->duckPitch);
        out->append(line);
        iter.Next();
    }
}
}
