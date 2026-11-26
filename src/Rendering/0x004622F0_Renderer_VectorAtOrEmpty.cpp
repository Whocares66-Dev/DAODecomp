namespace General {
class ObjectNodeLightReferenceSafePointer {
public:
    void* target;
    int unk4;
};
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace Renderer {
class VectorAtOrEmpty {
public:
    int unk0;
    int first;
    int last;
    static General::ObjectNodeLightReferenceSafePointer s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)((last - first) >> 3); }
    General::ObjectNodeLightReferenceSafePointer& operator[](unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(General::ObjectNodeLightReferenceSafePointer*)(first + pos * 8);
    }
    void* AtOrEmpty(unsigned int index);
};
}

// FUNCTION: 0x004622F0
void* Renderer::VectorAtOrEmpty::AtOrEmpty(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}
