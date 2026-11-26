#include <windows.h>
#include "ECBase/ECString.h"
#include "C2DASource.h" // verified class header (tools/adopt.py)
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <xstring>
#include "CRules.h" // verified class header (tools/adopt.py)
#include "GUI/GUISystem.h"
#include "CClientExoApp.h"

// From src/GUI/0x004CA960_Crc32.cpp
// Candidate for 0x004CA960 Crc32.

extern unsigned int g_crc32Table[256];

// FUNCTION: 0x004CA960
unsigned int Crc32(const unsigned char* data, unsigned int len)
{
    unsigned int crc = 0xffffffff;
    unsigned int i = 0;
    unsigned int n = len;
    if (n > 0) {
        do {
            unsigned int low = crc & 0xff;
            unsigned int idx = data[i] ^ low;
            crc = (crc >> 8) ^ g_crc32Table[idx];
            i = i + 1;
        } while (i < n);
    }
    return ~crc;
}

// From src/GUI/0x0051C580_Gui_Get2DACellAsString.cpp
// Candidate for 0x0051C580 Gui_Get2DACellAsString.

class GuiTable
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C(int row, int column, ECBase::ECString* out);
    virtual void vf0D(int row, int column, float* v);
    virtual void vf0E(int row, int column, int* v);
    virtual void vf0F(int row, int column, unsigned char* v);
    virtual void vf10(int row, int column, ECBase::ECString* out);
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15(int row, int column, int* type);
};

// FUNCTION: 0x0051C580
void Gui_Get2DACellAsString(GuiTable* table, ECBase::ECString* out, int row, int column)
{
    int type = -1;
    table->vf15(row, column, &type);
    if (type == 1) {
        int v = 0;
        table->vf0E(row, column, &v);
        out->IntToWide(v);
        return;
    }
    if (type == 2) {
        float f = 0.0f;
        table->vf0D(row, column, &f);
        out->FloatToWide(f);
        return;
    }
    if (type == 3) {
        unsigned char b = 0;
        table->vf0F(row, column, &b);
        out->IntToWide(b != 0);
        return;
    }
    if (type == 0 || type == 4) {
        table->vf0C(row, column, out);
    }
}

// From src/GUI/0x0051F110_ReplaceDesignerTags.cpp
// CRules embeds an abbreviated C2DASource declaration.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern CRules* g_rules;

ECBase::ECString ExpandDesignerTag(const ECBase::ECString& tag);

// Keep the character-search call out of line while inlining the public accessors below.
#pragma inline_depth(0)
__forceinline unsigned FindTagEnd(const ECBase::ECString* s, unsigned i)
{
    return s->find(L'>', i);
}

#pragma inline_depth(8)
// FUNCTION: 0x0051F110
void ReplaceDesignerTags(ECBase::ECString* param_1)
{
    ECBase::ECString* s = param_1;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = reinterpret_cast<C2DASource*>(store->FindTable(0x8f));
    if (table != 0) {
        ECBase::ECString a;
        ECBase::ECString b;
        // The game returns a signed row count from slot 0x14.
        typedef int(__thiscall * RowCount)(C2DASource*);
        int count = (*reinterpret_cast<RowCount**>(table))[0x14 / sizeof(RowCount)](table);
        for (int i = 0; i < count; ++i) {
            table->GetStringByIndices(i, 1, &a);
            table->GetStringByIndices(i, 2, &b);
            s->ReplaceAll(&a, &b);
        }
    }
    unsigned i = 0;
    if (i < s->size()) {
        do {
            const wchar_t* ch;
            if (i <= s->size()) {
                ch = &(*s)[i];
            } else {
                _ReadWriteBarrier();
                unsigned end = s->size();
                ch = &(*s)[end];
            }
            if (*ch == L'<') {
                unsigned j = FindTagEnd(s, i);
                if (j == (unsigned)-1)
                    break;
                ECBase::ECString tag = s->CheckedSubstring(i, j - i + 1);
                s->replace(i, tag.size(), ExpandDesignerTag(tag));
            }
            ++i;
        } while (i < s->size());
    }
}

// From src/GUI/0x007C9C40_GetFullMapScene.cpp
// Candidate for 0x007C9C40 GetFullMapScene. Check: python tools/daocheck.py <this file>

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x007C9C40
void* GetFullMapScene(void)
{
    return g_clientExoApp->guiSystem->Scene(0xf);
}

// From src/GUI/0x00A27970_SoftwareResample.cpp
// Candidate for 0x00A27970 SoftwareResample.

void __stdcall ResampleImage(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int mode);

// FUNCTION: 0x00A27970
void __cdecl SoftwareResample(void* dst, int dstWidth, int dstHeight, int dstPitch, void* src, int srcWidth,
    int srcHeight, int srcPitch, int bytesPerPixel)
{
    switch (bytesPerPixel) {
    case 1:
        ResampleImage((int)dst, dstWidth, dstHeight, dstPitch, (int)src, srcWidth, srcHeight, srcPitch, 3);
        return;
    case 3:
        ResampleImage((int)dst, dstWidth, dstHeight, dstPitch, (int)src, srcWidth, srcHeight, srcPitch, 2);
        return;
    case 4:
        ResampleImage((int)dst, dstWidth, dstHeight, dstPitch, (int)src, srcWidth, srcHeight, srcPitch, 1);
        return;
    }
}
