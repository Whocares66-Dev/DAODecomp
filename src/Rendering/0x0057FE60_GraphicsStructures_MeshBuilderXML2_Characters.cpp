#include "GraphicsStructures/XMLBuilder.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);
void* __cdecl memset(void* dst, int value, unsigned int count);
void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

namespace GraphicsStructures {
struct StreamDataXMLBuilder : XMLBuilder {
    int pad8[14];
    wchar_t* unk40;
    int unk44;
    unsigned int unk48;
};
}

namespace std {
template<class T> struct vector {
    int pad[3];
};
template<> struct vector<GraphicsStructures::XMLBuilder*> {
    int pad[3];
    GraphicsStructures::XMLBuilder** back();
};
}

namespace GraphicsStructures {
class MeshBuilderXML2 {
public:
    int pad0[7];
    std::vector<XMLBuilder*> unk1C;
    int pad28;
    bool unk2C;
    int pad30[4];
    void Characters(const wchar_t* text, int length);
};
}

// FUNCTION: 0x0057FE60
void GraphicsStructures::MeshBuilderXML2::Characters(const wchar_t* text, int length)
{
    if (!unk2C) {
        if ((*unk1C.back())->unk4 == 4) {
            StreamDataXMLBuilder* b = static_cast<StreamDataXMLBuilder*>(*unk1C.back());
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
                    operator_delete(b->unk40);
                }
                b->unk40 = dst;
            }
            memcpy(b->unk40 + b->unk44, text, length * 2);
            b->unk44 = b->unk44 + length;
            b->unk40[b->unk44] = 0;
        }
    }
}
