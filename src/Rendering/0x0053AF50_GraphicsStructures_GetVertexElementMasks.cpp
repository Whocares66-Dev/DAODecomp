// Candidate for 0x0053AF50 GraphicsStructures::GetVertexElementMasks.

namespace GraphicsStructures {

// FUNCTION: 0x0053AF50
bool __cdecl GetVertexElementMasks(void* elements, unsigned int* usageMask, unsigned int* texcoordMask, unsigned char* colorMask)
{
    static const unsigned int s_usageMask[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    *usageMask = 0;
    *texcoordMask = 0;
    *colorMask = 0;
    if (elements == 0) {
        return false;
    }
    if (*(int*)elements == -1) {
        return true;
    }
    int* p = (int*)((char*)elements + 0xc);
    do {
        *usageMask = *usageMask | s_usageMask[p[0]];
        if (p[0] == 5) {
            *texcoordMask = *texcoordMask | (1u << p[1]);
        }
        if (p[0] == 10) {
            *colorMask = (unsigned char)(*colorMask | (1 << p[1]));
        }
        p = p + 6;
    } while (p[-3] != -1);
    return true;
}

}
