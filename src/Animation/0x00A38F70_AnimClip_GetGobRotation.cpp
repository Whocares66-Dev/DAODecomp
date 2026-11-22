#include <intrin.h>
#include <wchar.h>
__forceinline void* operator new(size_t, void* p) throw() { return p; }
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Quaternion.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
// Keep each header's auxiliary declarations distinct from the verified classes.
#define StructReader ListElementReader
#define ImageView ListImageView
#include "Gff4/ListReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef StructReader
#define TemplateView StructTemplateView
#define ImageView StructImageView
#define ListReader StructListReader
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ListReader
#undef ImageView
#undef TemplateView
// Candidate for 0x00A38F70 AnimClip::GetGobRotation. Check: python tools/daocheck.py <this file>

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
        if (i >= (locals.list.first ? *locals.list.first : 0)) return false;
        new (&locals.root) Gff4::ListElementReader(locals.list.GetStructElement(i));
        locals.ref.offset = 0;
        field = ((Gff4::TemplateView*)locals.root.GetTemplateView(locals.tmp))->FindFieldById(4000);
        int r = wcscmp((wchar_t*)locals.root.ReadStringPtr(field, &locals.ref), L"gob_gobrotation");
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





