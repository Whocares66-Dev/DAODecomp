namespace ECBase {
class ECString {
public:
    int unk0;
    void* data4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned capacity18;
    static void __cdecl Format(void* dest, unsigned short* format, ...);
};
}

void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures {
struct NodeVec {
    void* unk0;
    void** first;
    void** last;
    struct Iter {
        NodeVec* container;
        void** ptr;
        Iter(NodeVec* c, void** p) : container(c), ptr(p) {}
        Iter& operator-=(int n) {
            if (ptr <= container->first) _invalid_parameter_noinfo();
            ptr = ptr - n;
            return *this;
        }
        Iter operator-(int n) const { Iter t = *this; t -= n; return t; }
        void*& operator*() const {
            if (ptr >= container->last) _invalid_parameter_noinfo();
            return *ptr;
        }
    };
    void*& back() {
        void** e = last;
        if (first > e) _invalid_parameter_noinfo();
        return *(Iter(this, e) - 1);
    }
};

class PHYToXMLBuilder {
public:
    char pad0[8];
    NodeVec nodes8;
    char pad1[0x20 - 0x14];
    ECBase::ECString str20;
    bool SetAttribute(void* element, void* name, void* value);
    void SetShapeRadius(float radius);
};
}

// FUNCTION: 0x005AD300
void GraphicsStructures::PHYToXMLBuilder::SetShapeRadius(float radius)
{
    static const wchar_t* s_Radius = L"Radius";
    ECBase::ECString* s = &str20;
    ECBase::ECString::Format(s, (unsigned short*)L"%f", (double)radius);
    void* value;
    if (s->capacity18 >= 8) {
        value = s->data4;
    } else {
        value = &s->data4;
    }
    SetAttribute(nodes8.back(), (void*)s_Radius, value);
}
