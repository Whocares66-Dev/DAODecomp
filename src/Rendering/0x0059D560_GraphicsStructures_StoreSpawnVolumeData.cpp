#include <windows.h>
#include "Gff4/TemplateView.h"

namespace Math {
struct Vector4f { float x, y, z, w; };
typedef struct { float x, y, z; } Vector3f;
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    unsigned int first;
    int unk8;
    T* At(unsigned int index);
};
}

// FlatRef.h cannot be used here: it conflicts with TemplateView.h and its
// FlatFile declaration omits the two array append methods.
namespace Gff4 {
class FlatRef {
public:
    TemplateView GetTemplateView();
    void SetByteField(void* field, const unsigned char* value);
    void SetDwordField(void* field, const unsigned int* value);
    void SetOffsetField(void* field, unsigned int value);
};
class FlatFile {
public:
    int AppendUShortArray(unsigned int count, const void* src);
    int AppendVector4Array(unsigned int count, const void* src);
};
}

namespace std {
template<class T> class vector {
public:
    T* begin();
    T* end();
};
}

extern char DAT_00c32398;
void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures {
template<class T> class Array : public ECBase::ECDynArray<T> {
public:
    Array(unsigned int capacity);
    ~Array() throw();
    void PushBack(void* value);
};

typedef struct {
    int type, unk4, unk8, unkC, unk10, unk14;
    unsigned char unk18, unk19;
    int unk1C, unk20, begin24, end28;
    int pad2C[5];
    std::vector<Math::Vector3f> pts40;
} StreamData;

__forceinline unsigned AppendVectors(Gff4::FlatFile* file, Array<Math::Vector4f>& arr)
{
    return file->AppendVector4Array(arr.first, arr.At(0));
}

// FUNCTION: 0x0059D560
void __stdcall StoreSpawnVolumeData(void* streamData, Gff4::FlatRef* dstRef)
{
    StreamData* stream = (StreamData*)streamData;
    unsigned char b;
    unsigned int d;
    if (stream->type == 1) {
        if (stream->unkC == 0 &&
            (stream->unk14 == 0 || stream->unk10 - (stream->unk10 / 3) * 3 == 0)) {
            b = 1;
            dstRef->SetByteField(dstRef->GetTemplateView().FindFieldById(0x1818), &b);
            d = stream->unkC;
            dstRef->SetDwordField(dstRef->GetTemplateView().FindFieldById(0x1819), &d);
            d = stream->unk10;
            dstRef->SetDwordField(dstRef->GetTemplateView().FindFieldById(0x181d), &d);
            d = stream->unk14;
            dstRef->SetDwordField(dstRef->GetTemplateView().FindFieldById(0x181e), &d);

            unsigned short* src;
            if (stream->begin24 != 0 && ((stream->end28 - stream->begin24) >> 1) != 0) {
                if ((unsigned)((stream->end28 - stream->begin24) >> 1) <= 0)
                    _invalid_parameter_noinfo();
                src = (unsigned short*)stream->begin24;
            } else {
                src = (unsigned short*)&DAT_00c32398;
            }
            unsigned int count = stream->unk10;
            Gff4::FlatFile* file = *(Gff4::FlatFile**)dstRef;
            unsigned int off = file->AppendUShortArray(count, src);
            dstRef->SetOffsetField(dstRef->GetTemplateView().FindFieldById(8), off);
            return;
        }
    } else if (stream->type == 2 &&
               (stream->unk8 == 2 || stream->unk10 - (stream->unk10 / 3) * 3 == 0)) {
        b = 0;
        dstRef->SetByteField(dstRef->GetTemplateView().FindFieldById(0x1818), &b);
        d = stream->unk4;
        dstRef->SetDwordField(dstRef->GetTemplateView().FindFieldById(0x1817), &d);
        d = stream->unk8;
        dstRef->SetDwordField(dstRef->GetTemplateView().FindFieldById(0x1819), &d);
        d = stream->unk10;
        dstRef->SetDwordField(dstRef->GetTemplateView().FindFieldById(0x181d), &d);
        b = stream->unk18;
        dstRef->SetByteField(dstRef->GetTemplateView().FindFieldById(0x181c), &b);
        b = stream->unk19;
        dstRef->SetByteField(dstRef->GetTemplateView().FindFieldById(0x181b), &b);
        d = stream->unk1C;
        dstRef->SetDwordField(dstRef->GetTemplateView().FindFieldById(0x181f), &d);

        Array<Math::Vector4f> arr(0);
        Math::Vector3f* p = stream->pts40.begin();
        if (p != stream->pts40.end()) {
            do {
                __declspec(align(16)) Math::Vector4f v;
                v.x = p->x;
                v.y = p->y;
                v.z = p->z;
                arr.PushBack(&v);
                ++p;
            } while (p != stream->pts40.end());
        }
        unsigned int off = AppendVectors(*(Gff4::FlatFile**)dstRef, arr);
        dstRef->SetOffsetField(dstRef->GetTemplateView().FindFieldById(0x10), off);
    }
}
}
