namespace std {
template<class T>
class vector {
public:
    void push_back(const T& v);
};
}

namespace GraphicsStructures {
class PHYToXMLBuilder {
public:
    char pad0[8];
    std::vector<unsigned int> nodes8;
    void PushNode(void* element);
};
}

// FUNCTION: 0x005AE970
void GraphicsStructures::PHYToXMLBuilder::PushNode(void* element)
{
    void* vt = *(void**)element;
    ((void (__stdcall*)(void*))((void**)vt)[1])(element);
    nodes8.push_back(*(unsigned int*)&element);
}
