#include "AnimTbi.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"

typedef std::_Tree<std::_Tmap_traits<AnimTbi::BlendMap::key_type, void *, AnimTbi::BlendMap::key_compare,
                                     AnimTbi::BlendMap::allocator_type, false> >
    BlendTree;
template <> BlendTree::_Nodeptr BlendTree::_Buynode();
template <> std::pair<BlendTree::iterator, bool> BlendTree::insert(const BlendTree::value_type &);
extern unsigned int DAT_00AF046C;

struct CurveListRef
{
    char *base;
    int offset;
};

AnimTbi::BlendCurves::~BlendCurves()
{
}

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
            Gff4::Field *field = reader->GetTemplateView(&rootTemplate)->FindFieldById(0xfc2);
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
                Gff4::Field *fromField = element.GetTemplateView(&fromTemplate)->FindFieldById(0xfbf);
                const wchar_t *from = static_cast<const wchar_t *>(element.ReadStringPtr(fromField, &defaultFrom));
                Gff4::Field *toField = element.GetTemplateView(&toTemplate)->FindFieldById(0xfc0);
                const wchar_t *to = static_cast<const wchar_t *>(element.ReadStringPtr(toField, &defaultTo));
                Gff4::Field *curveField = element.GetTemplateView(&curveTemplate)->FindFieldById(0xfc1);
                CurveListRef curve;
                element.MakeListReader(&curve, curveField);
                if (curve.base != 0 && curve.offset != -1)
                {
                    unsigned int *data = reinterpret_cast<unsigned int *>(curve.base + curve.offset);
                    if (*data == 8)
                    {
                        blendCurves.entries.insert(BlendMap::value_type(BlendMap::key_type(from, to), data + 1));
                    }
                }
            } while (++i < count);
        }
    }
}
