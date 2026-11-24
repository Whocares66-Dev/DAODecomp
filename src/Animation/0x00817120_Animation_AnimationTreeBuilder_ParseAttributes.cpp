// Isolate the legacy string stand-in from the verified standard string type.
#define wstring XMLBuilderWideString
#include "XMLParser2/XMLBuilderBase.h"
#undef wstring
#include <wchar.h>
#include <stdlib.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

namespace Animation {
class AnimationTreeBuilder : public XMLParser2::XMLBuilderBase {
public:
    struct Node {
        ECBase::ECString name;
        ECBase::ECString text;
        float unk38;
        int unk3C, unk40, unk44, unk48;
    };
    struct NodeVector {
        int pad;
        Node* first;
        Node* last;
        Node* end;
        Node* Back();
    };
    void ParseAttributes(unsigned short** attrs);
private:
    NodeVector nodesA;
    NodeVector nodesB;
    int ptrs[4];
    ECBase::ECString text;
    int unk54;
};
}

// FUNCTION: 0x00817120
void Animation::AnimationTreeBuilder::ParseAttributes(unsigned short** attrs) {
    int i = 0;
    if (unk54 == 4) {
        while (attrs[i] != 0) {
            if (wcscmp(L"Name", (const wchar_t*)attrs[i]) == 0)
                ((ECBase::ECString*)&nodesB.Back()->name)->Assign((const wchar_t*)attrs[i + 1]);
            if (wcscmp(L"Animation", (const wchar_t*)attrs[i]) == 0)
                ((ECBase::ECString*)&nodesB.Back()->text)->Assign((const wchar_t*)attrs[i + 1]);
            if (wcscmp(L"StartWeight", (const wchar_t*)attrs[i]) == 0)
                nodesB.Back()->unk38 = (float)wcstod((const wchar_t*)attrs[i + 1], 0);
            if (wcscmp(L"NoLoop", (const wchar_t*)attrs[i]) == 0) {
                short first = (short)*attrs[i + 1];
                if (first == 84 || first == 116)
                    nodesB.Back()->unk3C |= 1;
            }
            i += 2;
        }
    }
    if (unk54 == 2) {
        while (attrs[i] != 0) {
            if (wcscmp(L"Name", (const wchar_t*)attrs[i]) == 0)
                ((ECBase::ECString*)&text)->Assign((const wchar_t*)attrs[i + 1]);
            i += 2;
        }
    }
}
