extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    void* allocator;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const { if (!first) return 0; if (sizeof(T) == 4) return ((int)last-(int)first) >> 2; return ((int)last-(int)first) / (int)sizeof(T); }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
    static T s_default;
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}
namespace Animation {
class ModelAnimationTree {
public:
    class Entry {
    public:
        float GetClipLength();
        int pad0[3];
        float weight;
        int pad1[4];
        short pad2[9];
        bool alive;
    };
    int pad0[4];
    ECBase::ECDynArray<Entry> entries;
};
}
namespace GraphicsStructures {
class Object {
public:
    int CountPlayingAnimationEntries();
    int pad0[0x17c / 4];
    ECBase::ECDynArray<Animation::ModelAnimationTree*> animationTrees;
};
}
// FUNCTION: 0x00546A70
int GraphicsStructures::Object::CountPlayingAnimationEntries()
{
    int count = 0;
    for (unsigned i = 0; i < animationTrees.size(); ++i) {
        Animation::ModelAnimationTree* tree = animationTrees[i];
        int n = tree->entries.size();
        for (unsigned j = 0; (int)j < n; ++j) {
            Animation::ModelAnimationTree::Entry* e = &tree->entries[j];
            if (e && e->weight > 0.0f && e->alive && e->GetClipLength() > -1.0f)
                ++count;
        }
    }
    return count;
}

