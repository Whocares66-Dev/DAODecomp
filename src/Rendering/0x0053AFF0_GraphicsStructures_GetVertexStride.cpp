namespace GraphicsStructures {
class GraphicsStructures {
public:
    static unsigned int __cdecl CountVertexElements(void* elements);
    static unsigned int __cdecl GetVertexStride(void* elements);
};
}

__declspec(noinline) unsigned int __cdecl GraphicsStructures::GraphicsStructures::CountVertexElements(void* elements)
{
    if (elements == 0) {
        return 0;
    }
    unsigned int count = 0;
    char* p = (char*)elements;
    while (*(int*)p != -1) {
        p += 0x18;
        count++;
    }
    return count + 1;
}

struct VertexElement {
    int unk0;
    unsigned int offset;
    unsigned int type;
    int unk1;
    int unk2;
    int unk3;
};

// FUNCTION: 0x0053AFF0
unsigned int __cdecl GraphicsStructures::GraphicsStructures::GetVertexStride(void* elements)
{
    unsigned int count = CountVertexElements(elements);
    unsigned int r;
    if (count == 0) {
        r = 0;
    } else {
        VertexElement* e = (VertexElement*)elements + (count - 2);
        r = e->offset;
        switch (e->type) {
        case 0:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
        case 0xb:
        case 0xd:
        case 0xe:
        case 0xf:
            r += 4;
            break;
        case 1:
        case 7:
        case 10:
        case 0xc:
        case 0x10:
            r += 8;
            break;
        case 2:
            r += 0xc;
            break;
        case 3:
            r += 0x10;
            break;
        default:
            r = 0;
        }
    }
    return r;
}
