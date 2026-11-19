namespace std {
template<class T>
class vector {
public:
    unsigned first;
    unsigned second;
    unsigned last;
};
}

void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures {
class PHYToXMLBuilder {
public:
    char pad0[8];
    std::vector<void*> nodes8;
    int unk14;
    int unk18;
    bool SetAttribute(void* element, void* name, void* value);
    void SetShapeType(int shape);
};
}

// FUNCTION: 0x005AD170
void GraphicsStructures::PHYToXMLBuilder::SetShapeType(int shape)
{
    static const wchar_t* s_Type = L"Type";
    const wchar_t* value = 0;
    unk18 = shape;
    switch (shape) {
    case 2: value = L"Box"; break;
    case 3: value = L"Capsule"; break;
    case 4: value = L"Convex"; break;
    case 5: value = L"Mesh"; break;
    case 1: value = L"Sphere"; break;
    }
    std::vector<void*>* v = &nodes8;
    struct { unsigned a; unsigned b; } volatile tmp;
    unsigned last = v->last;
    if (v->second > last) {
        _invalid_parameter_noinfo();
    }
    tmp.a = (unsigned)v;
    tmp.b = last;
    if (last <= v->second) {
        _invalid_parameter_noinfo();
    }
    unsigned p = last - 4;
    if (p >= ((std::vector<void*>*)tmp.a)->last) {
        _invalid_parameter_noinfo();
    }
    SetAttribute(*(void**)p, (void*)s_Type, (void*)value);
}
