#include "PCH/ResourcesPCH.h"
#include "AnimTbi.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Gff4/FieldIds.h"
#include <wchar.h>

// Clip names come from different resources, so compare the text of each name.
// FUNCTION: 0x00A68FF0
bool AnimTbi::BlendKey::operator<(const BlendKey &other) const
{
    int fromOrder = wcscmp(fromClip, other.fromClip);
    return fromOrder < 0 || (fromOrder == 0 && wcscmp(toClip, other.toClip) < 0);
}

// FUNCTION: 0x00A69080 std::_Tree<std::_Tmap_traits<ECBase::ECString,AnimTbi *> >::_Rrotate
// FUNCTION: 0x00A690E0 std::_Tree<std::_Tmap_traits<AnimTbi::BlendKey,float *> >::_Min
// FUNCTION: 0x00A69100 std::_Tree<std::_Tmap_traits<AnimTbi::BlendKey,float *> >::_Lbound
// FUNCTION: 0x00A69140 std::_Tree<std::_Tmap_traits<AnimTbi::BlendKey,float *> >::_Rrotate
// FUNCTION: 0x00A691A0 std::_Tree<std::_Tmap_traits<AnimTbi::BlendKey,float *> >::_Buynode
// FUNCTION: 0x00A691F0 std::_Tree<std::_Tmap_traits<AnimTbi::BlendKey,float *> >::_Buynode
// FUNCTION: 0x00A69230 std::_Tree<std::_Tmap_traits<AnimTbi::BlendKey,float *> >::find
template AnimTbi::BlendCurves::Tree::iterator AnimTbi::BlendCurves::Tree::_Mybase::find(const AnimTbi::BlendKey &);

// FUNCTION: 0x00A692A0 Map<AnimTbi::BlendKey,float *>::FindValue

// FUNCTION: 0x00A69300
float *AnimTbi::FindBlendCurve(const wchar_t *fromClip, const wchar_t *toClip)
{
    const BlendKey key = {fromClip, toClip};
    return blendCurves.FindValue(key);
}

// FUNCTION: 0x00A69330 std::_Tree<std::_Tmap_traits<AnimTbi::BlendKey,float *>>::insert

// FUNCTION: 0x00A69420 Map<AnimTbi::BlendKey,float *>::~Map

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

// FUNCTION: 0x00A69820 WStringMap<AnimTbi *>::EraseAndDelete

// FUNCTION: 0x00A698A0
void AnimTbi::Release()
{
    if (--refCount == 0)
        s_cache.EraseAndDelete(name);
}

// FUNCTION: 0x00A69460
AnimTbi::AnimTbi(const ECBase::ECString &n) : refCount(0), name(n)
{
    file = Resources::Find(n, DAT_00AF046C);
    if (file.resource != 0)
    {
        unsigned int size = file.Size();
        Gff4::ImageView image(file.Data(), size);

        Gff4::ListReader list;
        {
            Gff4::StructReader root;
            Gff4::TemplateView rootTemplate;
            Gff4::StructReader *reader = image.GetRootStructReader(&root);
            Gff4::Field *field =
                reader->GetTemplateView(&rootTemplate)->FindFieldById(Gff4::FieldId::AnimationBlendcurveList);
            reader->ReadList(&list, field);
        }
        unsigned int count = Gff4::ListCount(list);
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
                const wchar_t *from = element.ReadStringPtr(fromField, &defaultFrom);
                Gff4::Field *toField =
                    element.GetTemplateView(&toTemplate)->FindFieldById(Gff4::FieldId::AnimationBlendcurveAnimTo);
                const wchar_t *to = element.ReadStringPtr(toField, &defaultTo);
                Gff4::Field *curveField =
                    element.GetTemplateView(&curveTemplate)->FindFieldById(Gff4::FieldId::AnimationBlendcurveData);
                typedef Gff4::StructReader::ListPointer ListPointer;
                ListPointer curve;
                element.MakeListReader(&curve, curveField);
                if (curve.data && curve.offset != ~0u && *ListPointer::HeaderAt(curve.data, curve.offset) == 8)
                {
                    const BlendKey key = {from, to};
                    float *data = const_cast<float *>(ListPointer::EntriesAt<float>(curve.data, curve.offset));
                    blendCurves.entries.insert(BlendCurves::Tree::value_type(key, data));
                }
            } while (++i < count);
        }
    }
}

// FUNCTION: 0x00AD4DB0 `dynamic initializer for 'AnimTbi::s_cache''
// FUNCTION: 0x00AD94E0 `dynamic atexit destructor for 'AnimTbi::s_cache''
WStringMap<AnimTbi *> AnimTbi::s_cache(0);
