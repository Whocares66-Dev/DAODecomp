namespace std {
template <class T>
struct vector {
    void push_back(const T& v);
};
}

namespace Animation {
class AnimSceneManagerDefault {
public:
    void OnObjectAdded(void* object);
private:
    int pad0[12];
    std::vector<unsigned int> animGroup;
};
}

// FUNCTION: 0x00810DB0
void Animation::AnimSceneManagerDefault::OnObjectAdded(void* object)
{
    void* piVar2 = ((void* (__thiscall*)(void*))(*(int*)(*(int*)object + 0x4c)))(object);
    if (piVar2 != 0) {
        unsigned int flags = ((unsigned int (__thiscall*)(void*))(*(int*)(*(int*)object + 0xa4)))(object);
        if ((flags & 0x40) == 0) {
            unsigned int id = ((unsigned int (__thiscall*)(void*))(*(int*)(*(int*)piVar2 + 8)))(piVar2);
            animGroup.push_back(id);
        }
    }
}
