#include <string.h>
#include <xmmintrin.h>
#include "Gff4/TemplateView.h"
namespace Gff4 {
class StructReader {
public:
    void* GetRootStructReader(void* out);
    void* GetTemplateView(void* out);
    void* ReadStringPtr(void* field, void* defaultValue);
    void* ReadListById(void* out, unsigned int fieldId);
    int pad[4];
};

class ListReader {
public:
    int* dataPtr;
    int pad[3];
    StructReader GetStructElement(unsigned int index);
};
class ImageView {
public:
    void* data;
    unsigned int size;
    void* GetRootStructReader(void* out);
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace EC {
namespace Cutscene {
class Curve {
public:
    Curve() {}
    Curve(const Gff4::StructReader& gff4Struct);
    float ValueAt(float time);
    int pad[11];
};
}
}

class Resources {
public:
    static Resources Find(void* name, unsigned int type);
    int Size();
    void* Data();
    void Release();
    void* resource;
    ~Resources() { Release(); }
};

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
        __declspec(align(4)) struct { Gff4::ImageView view; Gff4::ListReader list; Gff4::StructReader root; EC::Cutscene::Curve c1,c0,c2; } readers;
        readers.view.data = data; readers.view.size = size;
        if (readers.view.data != 0 && readers.view.size > 0x1c && ((int*)readers.view.data)[0] == 0x20464647 && ((int*)readers.view.data)[1] == 0x302e3456) {



            readers.view.GetRootStructReader(&readers.root);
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
                    if (readers.list.dataPtr == 0 || *readers.list.dataPtr != 3) {
                        Vec4 z;
                        *(__m128*)outLodPosition = *(__m128*)&z;
                    } else {
                        readers.c0.EC::Cutscene::Curve::Curve(readers.list.GetStructElement(0));
                        readers.c1.EC::Cutscene::Curve::Curve(readers.list.GetStructElement(1));
                        readers.c2.EC::Cutscene::Curve::Curve(readers.list.GetStructElement(2));
                        outLodPosition->x = readers.c0.ValueAt(0.0f);
                        outLodPosition->y = readers.c1.ValueAt(0.0f);
                        outLodPosition->z = readers.c2.ValueAt(0.0f);
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}





