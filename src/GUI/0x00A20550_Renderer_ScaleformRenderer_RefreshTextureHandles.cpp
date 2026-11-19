namespace Stub {
class Ref {
public:
    int GetDword_0x0();
};
}

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

namespace Renderer {

class ScaleformRenderer {
public:
    int pad0[0x400 / 4];
    int texSentinel;   // 0x400
    int texHead;       // 0x404

    void RefreshTextureHandles();
};

struct TexNode {
    int pad0[2];       // 0x00
    int link08;        // 0x08
    int nextLink;      // 0x0C
    int pad1[(0x38 - 0x10) / 4];
    int attr;          // 0x38
    int pad2;          // 0x3C
    int result;        // 0x40
};

}

// FUNCTION: 0x00A20550
void Renderer::ScaleformRenderer::RefreshTextureHandles()
{
    TexNode* node = texHead ? (TexNode*)(texHead - 8) : 0;
    for (;;) {
        TexNode* cur = node ? (TexNode*)((char*)node + 8) : 0;
        if ((int*)cur == &texSentinel) {
            break;
        }
        if (node->attr != 0) {
            Stub::Ref* r = (Stub::Ref*)&node->attr;
            int v = r->GetDword_0x0();
            SmartData::Attribute* a = (SmartData::Attribute*)v;
            node->result = a->Get();
        }
        node = node->nextLink ? (TexNode*)(node->nextLink - 8) : 0;
    }
}
