#include "Resources.h"  // verified class header (tools/adopt.py)
namespace Gff4 {
struct Field { unsigned int unk0; unsigned short type, unk6; unsigned int offset; };

class TemplateView {
public:
    Field* FindFieldById(unsigned int fieldId);
};

class StructReader {
public:
    void* image;
    unsigned int imageSize;
    unsigned int pad8;
    char* dataPtr;
    TemplateView* GetTemplateView(void* out);
    void GetStructField(void* out, void* field);
};

class ListReader {
public:
    char* dataPtr;
    void* image;
    unsigned int imageSize;
    unsigned int elemSize;
    void GetStructElement(void* out, unsigned int index);
__forceinline void Set(char* ptr,void* img,unsigned sz,unsigned ty) { dataPtr=ptr; image=img; imageSize=sz; elemSize=ty; }
};

class ImageView {
public:
    void* data;
    unsigned int size;
    void GetRootStructReader(void* out);
};

}



namespace Renderer {

class FrameBufferEffect;
FrameBufferEffect* LoadFBEffectFromGFF(void* gffStruct);

class FrameBufferEffect {
public:
    void SetEnabled(bool enabled);
};

class FrameBufferEffects {
public:
    unsigned char enabled;
    void Add(void* effect, unsigned char sort);
    void Sort();
    static void LoadFile(Resources* resource, FrameBufferEffects* manager);
};

}

// FUNCTION: 0x004582B0
void Renderer::FrameBufferEffects::LoadFile(Resources* resource, FrameBufferEffects* manager)
{
    Resources* res = (Resources*)resource;
    unsigned int size = (unsigned int)res->Size();
    void* data = res->Data();
    Gff4::ImageView view;
    view.data = data;
    view.size = size;
    if (data != 0 && size > 0x1c && ((int*)data)[0] == 0x20464647 && ((int*)data)[1] == 0x302e3456) {
        Gff4::StructReader reader;
        view.GetRootStructReader(&reader);
        Gff4::ListReader list;
        Gff4::StructReader elem;
        Gff4::Field* f = reader.GetTemplateView(&elem)->FindFieldById(0xbcf);
        if (f != 0) {
            reader.GetStructField(&list, f);
            FrameBufferEffect* p = Renderer::LoadFBEffectFromGFF(&list);
            if (p != 0) {
                ((Renderer::FrameBufferEffect*)p)->SetEnabled(true);
                ((FrameBufferEffects*)manager)->Add(p, 1);
            }
        } else {
            Gff4::Field* g = reader.GetTemplateView(&elem)->FindFieldById(0xbd2);
            if (g != 0) {
                int idx = *(int*)(reader.dataPtr + g->offset);
                if (idx != -1) {
                    list.Set((char*)((int)reader.image + idx + *(int*)((char*)reader.image + 0x18)),reader.image,reader.imageSize,(unsigned int)g->type);
                    if (list.dataPtr != 0) {
                        unsigned int count = *(unsigned int*)list.dataPtr;
                        unsigned int i = 0;
                        if (count > 0) {
                            do {
                                list.GetStructElement(&elem, i);
                                FrameBufferEffect* p = Renderer::LoadFBEffectFromGFF(&elem);
                                if (p != 0) {
                                    ((Renderer::FrameBufferEffect*)p)->SetEnabled(true);
                                    ((FrameBufferEffects*)manager)->Add(p, 0);
                                }
                                i++;
                            } while (i < count);
                        }
                        ((FrameBufferEffects*)manager)->Sort();
                    }
                }
            }
        }
    }
}
