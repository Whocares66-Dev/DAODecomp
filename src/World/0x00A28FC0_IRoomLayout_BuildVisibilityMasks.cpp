#include <string.h>
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    unsigned int size() const { if (_Myfirst == 0) return 0; return _Mylast - _Myfirst; }
    T* data() {
        if(size() > 0) {
            T* ptr = _Myfirst;
            if(!(ptr <= _Mylast)) _invalid_parameter_noinfo();
            if(!(ptr < _Mylast)) _invalid_parameter_noinfo();
            return ptr;
        } else return 0;
    }
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};
}

struct Bits4 { unsigned int w[4]; };
class RoomMask {
public:
    Bits4 vis, own;
    void SetOwn(int index);
    Bits4* FromIndex(Bits4* out, int index);
};

class IRoomLayout;

class IAreaLayout {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual IRoomLayout* vf10(int index);
};

void _invalid_parameter_noinfo();

class IRoomLayout {
public:
    virtual ~IRoomLayout();
    virtual bool IsLoaded();
    virtual void EnsureFrameBufferEffects();
    virtual bool LoadRml(void* arg1, void* arg2);
    virtual void* GetSceneObject(unsigned int index);
    virtual unsigned int GetSceneObjectCount();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual int GetIndex();
    int pad0[(0xB4 - 4) / 4];
    std::vector<int> visibilityList;   // +0xB4
    int pad1[(0x278 - 0xC0) / 4];
    RoomMask masks;                 // +0x278: masks[0] roomBits, masks[1] visibleBits
    void BuildVisibilityMasks(IAreaLayout* param_1);
};

// FUNCTION: 0x00A28FC0
void IRoomLayout::BuildVisibilityMasks(IAreaLayout* param_1)
{
    if (param_1 != 0) {
        unsigned int uVar4;
        if (visibilityList._Myfirst == 0) uVar4 = 0;
        else uVar4 = visibilityList._Mylast - visibilityList._Myfirst;
        int* base = visibilityList.data();
        RoomMask* rb = &masks;
        int iVar2 = GetIndex();
        rb->SetOwn(iVar2);
        unsigned int uVar6 = 0;
        if (uVar4 > 0) {
            do {
                IRoomLayout* piVar3 = param_1->vf10(base[uVar6]);
                if (piVar3 != 0) {
                    int iVar2b = piVar3->GetIndex();
                    struct { Bits4 mask; } storage;
                    Bits4& tmp = storage.mask;
                    rb->FromIndex(&tmp, iVar2b);
                    Bits4* vb = &rb->own;
                    vb->w[0] = vb->w[0] | tmp.w[0];
                    vb->w[1] = vb->w[1] | tmp.w[1];
                    vb->w[2] = vb->w[2] | tmp.w[2];
                    vb->w[3] = vb->w[3] | tmp.w[3];
                }
                uVar6 = uVar6 + 1;
            } while (uVar6 < uVar4);
        }
    }
    else {
        memset(&masks.vis, -1, 16);
        memset(&masks.own, -1, 16);
    }
}
