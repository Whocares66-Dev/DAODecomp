namespace OC3Ent { namespace Face {
class FxUseAllocator {};

class FxObject : public FxUseAllocator {
public:
    virtual void vf00();
    virtual void vf04();
    virtual ~FxObject();
    virtual void vf0C();
};

class FxNamedObject : public FxObject {
public:
    virtual ~FxNamedObject();
    int unk4;
};

class FxBone : public FxNamedObject {
public:
    virtual ~FxBone();
    float unk8[3];
    float unk14[4];
    float unk24[3];
};

struct UnkElement {
    unsigned unk0;
    FxBone bone;
};

template<class T> struct FxArrayBase {
    T* data;
    unsigned capacity;
    unsigned size;
    ~FxArrayBase();
};

struct UnkBone {
    FxBone bone;
    float unk30[4];
    unsigned unk40;
    float unk44;
    float unk48;
    FxArrayBase<UnkElement> unk4C;
};
}}

using OC3Ent::Face::UnkBone;
// Destroys each master bone list record and its trailing array in the range.
// FUNCTION: 0x00A19440
void FUN_00A19440(UnkBone* first, UnkBone* last) {
    while (first != last) {
        UnkBone* next = first + 1;
        if (first) {
            first->~UnkBone();
            ++first;
        } else {
            first = next;
        }
    }
}
