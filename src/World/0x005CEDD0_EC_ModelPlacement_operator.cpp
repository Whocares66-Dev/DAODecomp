#include <windows.h>
#include <xmmintrin.h>

namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
    ~wstring();
private:
    int pad[7];
};
}

namespace stdext {
template<class K, class V>
class hash_map {
public:
    void* _Copy(void* other);
};
}

namespace GraphicsStructures {
class ObjectParams {
public:
    void* operator=(void* source);
    ~ObjectParams();
private:
    int pad[0x23];
};
}

namespace EC {
class ModelPlacementOverrides {
public:
    ~ModelPlacementOverrides();
private:
    int pad[0x15];
};

class ModelPlacement {
public:
    void* operator=(void* other);
private:
    int pad0[4];
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    std::wstring unk24;
    std::wstring unk40;
    ModelPlacementOverrides overrides;
    GraphicsStructures::ObjectParams unkB0;
    unsigned char unk13c;
    unsigned char unk13d;
};
}

// FUNCTION: 0x005CEDD0
void* EC::ModelPlacement::operator=(void* other) {
    ModelPlacement* o = (ModelPlacement*)other;
    *(__m128*)this = *(__m128*)other;
    unk10 = o->unk10;
    unk14 = o->unk14;
    unk18 = o->unk18;
    unk1C = o->unk1C;
    unk20 = o->unk20;
    unk24 = o->unk24;
    unk40 = o->unk40;
    if (&overrides != &o->overrides) {
        ((stdext::hash_map<unsigned int, std::wstring>*)&overrides)->_Copy(&o->overrides);
    }
    unkB0.operator=(&o->unkB0);
    unk13c = o->unk13c;
    unk13d = o->unk13d;
    return this;
}
