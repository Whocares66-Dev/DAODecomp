#include <string.h>
#include <xmmintrin.h>
#include "Resources.h"
#include "Gff4/TemplateView.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "EC/Cutscene/Curve.h"
#include "Math/Vector4f.h"

extern int DAT_00AF046C;
extern wchar_t DAT_00ADEF14[];

namespace EC
{
namespace Cutscene
{
char __cdecl ReadAreaTagAndLodPosition(void *resourceName, ECBase::ECString *outAreaTag,
                                       Math::Vector4f *outLodPosition);
}
} // namespace EC

// FUNCTION: 0x007D2E70
char __cdecl EC::Cutscene::ReadAreaTagAndLodPosition(void *resourceName, ECBase::ECString *outAreaTag,
                                                     Math::Vector4f *outLodPosition)
{
    Resources res = Resources::Find(resourceName, DAT_00AF046C);
    if (res.resource != 0)
    {
        unsigned int size = res.Size();
        void *data = res.Data();
        // Keep the original eight-byte image workspace; only the header prefix is
        // used.
        __declspec(align(4)) struct
        {
            Gff4::ImageView view;
            Gff4::ListReader list;
            Gff4::StructReader root;
            unsigned int c1[sizeof(Curve) / 4], c0[sizeof(Curve) / 4], c2[sizeof(Curve) / 4];
        } readers;
        readers.view.data = data;
        readers.view.size = size;
        if (readers.view.IsValid())
        {
            readers.view.GetRootStructReader(&readers.root);
            const wchar_t *def = DAT_00ADEF14;
            wchar_t *s;
            {
                Gff4::TemplateView tv;
                void *field = ((Gff4::TemplateView *)readers.root.GetTemplateView(&tv))->FindFieldById(0xbc2);
                s = (wchar_t *)readers.root.ReadStringPtr(field, &def);
            }
            if (s != 0)
            {
                if (wcslen(s) != 0)
                {
                    outAreaTag->Assign(s);
                    readers.root.ReadListById(&readers.list, 0x1393);
                    if (readers.list.elements == 0 || *readers.list.elements != 3)
                    {
                        Math::Vector4f z(0.0f, 0.0f, 0.0f);
                        outLodPosition->v = z.v;
                    }
                    else
                    {
                        ((Curve *)readers.c0)->EC::Cutscene::Curve::Curve(&readers.list.GetStructElement(0));
                        ((Curve *)readers.c1)->EC::Cutscene::Curve::Curve(&readers.list.GetStructElement(1));
                        ((Curve *)readers.c2)->EC::Cutscene::Curve::Curve(&readers.list.GetStructElement(2));
                        outLodPosition->x = ((Curve *)readers.c0)->ValueAt(0.0f);
                        outLodPosition->y = ((Curve *)readers.c1)->ValueAt(0.0f);
                        outLodPosition->z = ((Curve *)readers.c2)->ValueAt(0.0f);
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}
