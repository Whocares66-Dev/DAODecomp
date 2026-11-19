namespace GraphicsStructures {
class GraphicsStructures {
public:
    static unsigned int __cdecl CountVertexElements(void* elements);
};
}

// FUNCTION: 0x0053AFD0
unsigned int __cdecl GraphicsStructures::GraphicsStructures::CountVertexElements(void* elements)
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
