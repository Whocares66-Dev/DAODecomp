#include "GraphicsStructures/StreamDataXMLBuilder.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
void* __cdecl memset(void* dst, int value, unsigned int count);
void* __cdecl memcpy(void* dst, const void* src, unsigned int count);


namespace GraphicsStructures {
class MeshBuilderXML2 {
public:
    int pad0[7];
    ECBase::ECDynArray<XMLBuilder*> unk1C;
    bool unk2C;
    int pad30[4];
    void CharacterData(const wchar_t* text, int length);
};
}

// FUNCTION: 0x0057FE60
void GraphicsStructures::MeshBuilderXML2::CharacterData(const wchar_t* text, int length)
{
    if (!unk2C) {
        if ((unk1C.Back())->unk4 == 4) {
            StreamDataXMLBuilder* b = static_cast<StreamDataXMLBuilder*>(unk1C.Back());
            int need = b->unk44 + length;
            if (b->unk48 <= (unsigned int)need + 1) {
                unsigned int cap = (unsigned int)need * 2 + 2;
                if (cap < 0x1000) {
                    cap = 0x1000;
                }
                wchar_t* dst = new wchar_t[cap];
                memset(dst, 0, cap * 2);
                b->unk48 = cap;
                if (b->unk40 != 0) {
                    memcpy(dst, b->unk40, b->unk44 * 2);
                    ::operator delete(b->unk40);
                }
                b->unk40 = dst;
            }
            memcpy(b->unk40 + b->unk44, text, length * 2);
            b->unk44 = b->unk44 + length;
            b->unk40[b->unk44] = 0;
        }
    }
}
