#include <string.h>
#define _interlockedbittestandset intrinsic_bittestandset
#define _interlockedbittestandreset intrinsic_bittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <xmmintrin.h>
#include "Resources.h"
#include "Gff4/TemplateView.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
// Isolate the legacy helper declarations bundled with each reader header.
#define StructReader ListElementReader
#define ImageView ListImageView
#include "Gff4/ListReader.h"
#undef ImageView
#undef StructReader
#define wstring StructReaderWString
#define Field StructReaderField
#define TemplateView StructReaderTemplateView
#define ImageView StructReaderImageView
#define ListReader StructReaderListReader
#include "Gff4/StructReader.h"
#undef ListReader
#undef ImageView
#undef TemplateView
#undef Field
#undef wstring
#define StructReader CurveStructReader
#define ListReader CurveListReader
#include "EC/Cutscene/Curve.h"
#undef ListReader
#undef StructReader

extern int DAT_00AF046C;
extern wchar_t DAT_00ADEF14[];

struct __declspec(align(16)) Vec4 { float x, y, z, w; Vec4() : x(0.0), y(0.0), z(0.0) {} };

namespace EC { namespace Cutscene { char __cdecl ReadAreaTagAndLodPosition(void* resourceName, ECBase::ECString* outAreaTag, Vec4* outLodPosition); }}
// FUNCTION: 0x007D2E70
char __cdecl EC::Cutscene::ReadAreaTagAndLodPosition(void* resourceName, ECBase::ECString* outAreaTag, Vec4* outLodPosition)
{
    Resources res = Resources::Find(resourceName, DAT_00AF046C);
    if (res.resource != 0) {
        unsigned int size = res.Size();
        int* data = (int*)res.Data();
        // Keep the original eight-byte image workspace; only the header prefix is used.
        __declspec(align(4)) struct {
            unsigned int view[2];
            Gff4::ListReader list;
            Gff4::StructReader root;
            unsigned int c1[sizeof(Curve) / 4], c0[sizeof(Curve) / 4], c2[sizeof(Curve) / 4];
        } readers;
        readers.view[0] = (unsigned int)data; readers.view[1] = size;
        if (readers.view[0] != 0 && readers.view[1] > 0x1c && ((int*)readers.view[0])[0] == 0x20464647 && ((int*)readers.view[0])[1] == 0x302e3456) {



            ((Gff4::ImageView*)readers.view)->GetRootStructReader(&readers.root);
            const wchar_t* def = DAT_00ADEF14;
            wchar_t* s;
            {

                Gff4::TemplateView tv;
                void* field = ((Gff4::TemplateView*)readers.root.GetTemplateView(&tv))->FindFieldById(0xbc2);
                s = (wchar_t*)readers.root.ReadStringPtr(field, &def);
            }
            if (s != 0) {
                if (wcslen(s) != 0) {
                    ((ECBase::ECString*)outAreaTag)->Assign(s);
                    readers.root.ReadListById(&readers.list, 0x1393);
                    if (readers.list.elements == 0 || *readers.list.elements != 3) {
                        Vec4 z;
                        *(__m128*)outLodPosition = *(__m128*)&z;
                    } else {
                        ((Curve*)readers.c0)->EC::Cutscene::Curve::Curve(&readers.list.GetStructElement(0));
                        ((Curve*)readers.c1)->EC::Cutscene::Curve::Curve(&readers.list.GetStructElement(1));
                        ((Curve*)readers.c2)->EC::Cutscene::Curve::Curve(&readers.list.GetStructElement(2));
                        outLodPosition->x = ((Curve*)readers.c0)->ValueAt(0.0f);
                        outLodPosition->y = ((Curve*)readers.c1)->ValueAt(0.0f);
                        outLodPosition->z = ((Curve*)readers.c2)->ValueAt(0.0f);
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}





