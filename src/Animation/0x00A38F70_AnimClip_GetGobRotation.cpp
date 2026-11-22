#include <intrin.h>
#include <wchar.h>
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Quaternion.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
// Candidate for 0x00A38F70 AnimClip::GetGobRotation. Check: python tools/daocheck.py <this file>

namespace Gff4 {


class StructReader {
public:
    int unk0[4];
    void* GetTemplateView(void* out);
    void* ReadList(void* out, void* field);
    wchar_t* ReadStringPtr(void* field, void* out);
    void* MakeListReader(void* out, void* field);
};

class ListReader {
public:
    unsigned int* count;
    unsigned int pad[3];
    void GetStructElement(StructReader* out, unsigned int index);
};


}





class AnimClip {
public:
    char pad0[0xc];
    unsigned int animId;
    bool GetGobRotation(int timeMs, Quaternion* out);
    static float* __cdecl SampleRotationKeys(float* out, void* keys, unsigned int count, float time);
};

struct ValueRef { char* offset; unsigned int length; int pad[2]; };

// FUNCTION: 0x00A38F70
bool AnimClip::GetGobRotation(int timeMs, Quaternion* out)
{
    struct { ValueRef ref; Gff4::StructReader root; Gff4::ListReader list; float tmp[4]; } locals;
    Gff4::StructReader* sr = (Gff4::StructReader*)((Gff4::ImageView*)this)->GetRootStructReader(&locals.root);
    void* field = ((Gff4::TemplateView*)sr->GetTemplateView(&locals.ref))->FindFieldById(0xfa5);
    sr->ReadList(&locals.list, field);

    unsigned int i = 0;
    for (;;) {
        if (i >= (locals.list.count ? *locals.list.count : 0)) return false;
        locals.list.GetStructElement(&locals.root, i);
        locals.ref.offset = 0;
        field = ((Gff4::TemplateView*)locals.root.GetTemplateView(locals.tmp))->FindFieldById(4000);
        int r = wcscmp(locals.root.ReadStringPtr(field, &locals.ref), L"gob_gobrotation");
        if (r == 0) {
            field = ((Gff4::TemplateView*)locals.root.GetTemplateView(locals.tmp))->FindFieldById(0xfa4);
            locals.root.MakeListReader(&locals.ref, field);
            char* base = locals.ref.offset;
            if (!base) return false;
            unsigned int offset = locals.ref.length;
            if (offset != -1 && *(unsigned int*)(base + offset) != 0) {
                _ReadWriteBarrier();
                float t = (float)((double)timeMs / 1000.0);
                float* pf = SampleRotationKeys(locals.tmp, (void*)(base + (offset + 4)),
                                               *(unsigned int*)(base + offset) / 5, t);
                out->x = pf[0];
                out->y = pf[1];
                out->z = pf[2];
                out->w = pf[3];
                return true;
            }
            return false;
        }
        i++;
    }
    return false;
}





