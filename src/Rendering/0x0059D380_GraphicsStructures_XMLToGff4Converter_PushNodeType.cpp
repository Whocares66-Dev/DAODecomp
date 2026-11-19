namespace std {
template <class T>
struct vector {
    void push_back(const T& value);
};
}

namespace GraphicsStructures {
int __stdcall ParseNodeType(void* name);

class XMLToGff4Converter {
public:
    void PushNodeType(void* name);
    int pad0[0x30];
    std::vector<unsigned int> nodeTypes;
};
}

// FUNCTION: 0x0059D380
void GraphicsStructures::XMLToGff4Converter::PushNodeType(void* name)
{
    unsigned int type = ParseNodeType(name);
    nodeTypes.push_back(type);
}
