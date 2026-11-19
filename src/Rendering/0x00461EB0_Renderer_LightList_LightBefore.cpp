namespace Renderer {
class LightList {
public:
    int pad0[0x184 / 4];
    float unk184;
    int pad1[(0x194 - 0x188) / 4];
    unsigned char unk194;
    unsigned char pad2[2];
    unsigned char unk197;
    static bool LightBefore(void* a, void* b);
};
}

// FUNCTION: 0x00461EB0
bool __cdecl Renderer::LightList::LightBefore(void* a, void* b) {
    Renderer::LightList* pa = (Renderer::LightList*)a;
    Renderer::LightList* pb = (Renderer::LightList*)b;
    if (pa->unk194 == 1 && pb->unk194 == 0) {
        return true;
    }
    if (pa->unk194 != 0 || pb->unk194 != 1) {
        if (pa->unk197 < pb->unk197) {
            return true;
        }
        if (pa->unk197 <= pb->unk197 && pa->unk184 > pb->unk184) {
            return true;
        }
    }
    return false;
}
