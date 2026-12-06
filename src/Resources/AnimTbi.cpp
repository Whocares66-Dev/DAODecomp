#include "PCH/ResourcesPCH.h"
#include "AnimTbi.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Gff4/FieldIds.h"
#include <wchar.h>

extern const unsigned int DAT_00AF046C;

typedef std::_Tree<std::_Tmap_traits<AnimTbi::BlendMap::key_type, void *, AnimTbi::BlendMap::key_compare,
                                     AnimTbi::BlendMap::allocator_type, false> >
    BlendTree;

template __declspec(noinline) BlendTree::_Nodeptr BlendTree::_Buynode();

// Clip names come from different resources, so compare the text of each name.
// FUNCTION: 0x00A68FF0
bool AnimTbi::BlendKey::operator<(const BlendKey &other) const
{
    int fromOrder = wcscmp(fromClip, other.fromClip);
    return fromOrder < 0 || (fromOrder == 0 && wcscmp(toClip, other.toClip) < 0);
}

template __declspec(noinline) BlendTree::iterator BlendTree::find(const BlendTree::key_type &);

// FUNCTION: 0x00A692A0
void *&AnimTbi::BlendCurves::FindValueAddress(const BlendMap::key_type &key)
{
    BlendMap::iterator entry;
    entry = entries.find(key);
    if (entry != entries.end())
        return entry->second;
    return defaultCurve;
}

// FUNCTION: 0x00A69300
void *AnimTbi::FindBlendCurve(void *fromClip, void *toClip)
{
    const BlendKey key(static_cast<const wchar_t *>(fromClip), static_cast<const wchar_t *>(toClip));
    return blendCurves.FindValueAddress(key);
}

// FUNCTION: 0x00A69330 std::_Tree<std::_Tmap_traits<AnimTbi::BlendKey,void *>>::insert
template __declspec(noinline) std::pair<BlendTree::iterator, bool> BlendTree::insert(const BlendTree::value_type &);

// FUNCTION: 0x00A69460
AnimTbi::AnimTbi(const ECBase::ECString &n) : refCount(0), name(n)
{
    file = Resources::Find(n, DAT_00AF046C);
    if (file.resource != 0)
    {
        Gff4::ImageView image;
        unsigned int size = file.Size();
        image.data = file.Data();
        image.size = size;

        Gff4::ListReader list;
        {
            Gff4::StructReader root;
            Gff4::TemplateView rootTemplate;
            Gff4::StructReader *reader = static_cast<Gff4::StructReader *>(image.GetRootStructReader(&root));
            Gff4::Field *field =
                reader->GetTemplateView(&rootTemplate)->FindFieldById(Gff4::FieldId::AnimationBlendcurveList);
            reader->ReadList(&list, field);
        }
        unsigned int count = list.first ? *list.first : 0;
        unsigned int i = 0;
        if (i < count)
        {
            const wchar_t *defaultFrom = 0;
            const wchar_t *defaultTo = 0;
            do
            {
                Gff4::StructReader element = list.GetStructElement(i);
                Gff4::TemplateView fromTemplate, toTemplate, curveTemplate;
                Gff4::Field *fromField =
                    element.GetTemplateView(&fromTemplate)->FindFieldById(Gff4::FieldId::AnimationBlendcurveAnimFrom);
                const wchar_t *from = static_cast<const wchar_t *>(element.ReadStringPtr(fromField, &defaultFrom));
                Gff4::Field *toField =
                    element.GetTemplateView(&toTemplate)->FindFieldById(Gff4::FieldId::AnimationBlendcurveAnimTo);
                const wchar_t *to = static_cast<const wchar_t *>(element.ReadStringPtr(toField, &defaultTo));
                Gff4::Field *curveField =
                    element.GetTemplateView(&curveTemplate)->FindFieldById(Gff4::FieldId::AnimationBlendcurveData);
                Gff4::StructReader::ListPointer curve;
                element.MakeListReader(&curve, curveField);
                if (curve.data != 0 && curve.offset != -1)
                {
                    unsigned int *data = reinterpret_cast<unsigned int *>(curve.data + curve.offset);
                    if (*data == 8)
                    {
                        blendCurves.entries.insert(BlendMap::value_type(BlendMap::key_type(from, to), data + 1));
                    }
                }
            } while (++i < count);
        }
    }
}

// FUNCTION: 0x00A696B0
AnimTbi::~AnimTbi()
{
    blendCurves.entries.clear();
}

// FUNCTION: 0x00A69770
AnimTbi *AnimTbi::Acquire(const ECBase::ECString &name)
{
    AnimTbi *tbi = s_cache.GetOrDefault(name);
    if (!tbi)
    {
        tbi = new AnimTbi(name);
        s_cache.Insert(name, tbi);
    }
    ++tbi->refCount;
    return tbi;
}

struct AnimTbiCache : public WStringMap<AnimTbi *>
{
    __declspec(noinline) void EraseAndDelete(const ECBase::ECString &key);
};

// FUNCTION: 0x00A69820
void AnimTbiCache::EraseAndDelete(const ECBase::ECString &key)
{
    Map::iterator found;
    found = map.find(key);
    if (found != map.end())
    {
        delete found->second;
        map.erase(found);
    }
}

// FUNCTION: 0x00A698A0
void AnimTbi::Release()
{
    refCount = refCount - 1;
    if (refCount == 0)
    {
        static_cast<AnimTbiCache &>(s_cache).EraseAndDelete(name);
    }
}

// FUNCTION: 0x00AD4DB0 `dynamic initializer for 'AnimTbi::s_cache''
// FUNCTION: 0x00AD94E0 `dynamic atexit destructor for 'AnimTbi::s_cache''
WStringMap<AnimTbi *> AnimTbi::s_cache(0);
