// Candidate for 0x007D1AF0 Stage::GetCameraCount.

namespace Gff4 {
struct FieldDesc {
    unsigned int id;
    unsigned short type;
    unsigned short flags;
    int offset;
};

struct TemplateView {
    FieldDesc* FindFieldById(unsigned int fieldId);
};

struct ImageView {
    char pad0[0x18];
    int dataBase;
    void* GetRootStructReader(void* out);
};

struct ListReader {
    unsigned int* dataPtr;
    ImageView* image;
    unsigned int imageSize;
    unsigned int flags;

    __forceinline unsigned int GetCount() {
        if (dataPtr != 0)
            return *dataPtr;
        return 0;
    }
};

struct StructReader {
    ImageView* image;
    unsigned int imageSize;
    unsigned int unk8;
    char* dataPtr;
    TemplateView* GetTemplateView(void* out);

    __forceinline ListReader GetList(FieldDesc* f) {
        ListReader r;
        int iVar1 = 0;
        if (f == 0 || (iVar1 = *(int*)(dataPtr + f->offset)) == -1) {
            r.dataPtr = 0;
            r.image = 0;
            r.imageSize = 0;
            r.flags = 0xffffffff;
        } else {
            r.dataPtr = (unsigned int*)((char*)image + image->dataBase + iVar1);
            r.image = image;
            r.imageSize = imageSize;
            r.flags = f->flags;
        }
        return r;
    }
};
}

class Stage {
public:
    void* data;
    unsigned size;

    unsigned int GetCameraCount();
};

// FUNCTION: 0x007D1AF0
unsigned int Stage::GetCameraCount()
{
    Gff4::StructReader local20;
    int local10[4];

    Gff4::ImageView* view = (Gff4::ImageView*)this;
    view->GetRootStructReader(&local20);
    Gff4::FieldDesc* field = local20.GetTemplateView(local10)->FindFieldById(0x2af9);
    Gff4::ListReader list = local20.GetList(field);
    return list.GetCount();
}
