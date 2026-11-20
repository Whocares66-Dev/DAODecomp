#include <windows.h>

void __cdecl _invalid_parameter_noinfo();

class ResourceHandle {
public:
    void operator=(int* src);
    int unk0;
    int unk4;
};

namespace General {
class SafePointer {
public:
    void* Assign(void* target);
    int pad0[2];
};
}

namespace Animation {
class WeightTween {
public:
    void SetImmediate(float value);
    int pad0[10];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    T& vec_at(unsigned int index) {
        if (!(index < size())) {
            _invalid_parameter_noinfo();
        }
        return first[index];
    }
    T& operator[](unsigned int index) {
        if (index < size()) {
            return vec_at(index);
        }
        return s_default;
    }
    int alval;
    T* first;
    T* last;
    T* end;
};
}

struct Node {
    int pad[5];
    unsigned int count;
    int pad2;
};

namespace Animation {

class AnimationTree {
public:
    void* CreateInstance();
    char pad0[0x10];
    int unk10;
    int unk14;
    Node* unk18;
    unsigned int unk1C;
    ResourceHandle* unk20;
};

class ModelAnimationTree {
public:
    ModelAnimationTree();
    void ResizeEntries(unsigned int count);

    struct Entry {
        ResourceHandle handle;
        WeightTween tween;
        short pad30;
        bool active;
        char pad33;
    };
    int vptr;
    int unk4;
    General::SafePointer unk8;
    ECBase::ECDynArray<Entry> entries;
    int pad20[16];
};

}

// FUNCTION: 0x00813510
void* Animation::AnimationTree::CreateInstance()
{
    Animation::ModelAnimationTree* tree = new Animation::ModelAnimationTree();
    ECBase::ECDynArray<Animation::ModelAnimationTree::Entry>* entries = &tree->entries;
    ((Animation::ModelAnimationTree*)entries)->ResizeEntries(unk1C);
    for (unsigned int i = 0; i < unk1C; i++) {
        Animation::ModelAnimationTree::Entry& e = tree->entries[i];
        e.handle = (int*)&unk20[i];
        bool active = unk18[i].count > 0;
        e.active = active;
        if (active) {
            e.tween.SetImmediate(1.0f);
        }
    }
    tree->unk8.Assign(this);
    return tree;
}
