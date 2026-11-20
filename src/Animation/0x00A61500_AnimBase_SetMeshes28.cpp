#include <windows.h>

namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

void __cdecl _invalid_parameter_noinfo();

class AnimModel {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68(int arg, std::vector<void*>* list);
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual unsigned int vfA4();
};

class MeshNode {
public:
    char pad0[0x24];
    unsigned int flags24;
    int value28;
};

class AnimBase {
public:
    static bool __stdcall SetMeshes28(void* model, int value);
};

// FUNCTION: 0x00A61500
bool __stdcall AnimBase::SetMeshes28(void* model, int value)
{
    bool found = false;
    if (model != 0) {
        std::vector<void*> list(0);
        AnimModel* m = (AnimModel*)model;
        m->vf68(1, &list);
        unsigned int flags = m->vfA4();
        bool all = ((flags >> 16) & 1) != 0;
        void** base;
        if (list.first != 0 && (list.first == 0 ? 0 : (int)(list.last - list.first)) != 0) {
            base = list.first;
            if (list.first > list.last) {
                _invalid_parameter_noinfo();
            }
            if (base >= list.last) {
                _invalid_parameter_noinfo();
            }
        } else {
            base = 0;
        }
        unsigned int count;
        if (list.first == 0) {
            count = 0;
        } else {
            count = list.last - list.first;
        }
        for (unsigned int i = 0; i < count; ++i) {
            MeshNode* node = (MeshNode*)base[i];
            if (all || (node->flags24 & 0x4000)) {
                node->value28 = value;
                found = true;
            }
        }
    }
    return found;
}
