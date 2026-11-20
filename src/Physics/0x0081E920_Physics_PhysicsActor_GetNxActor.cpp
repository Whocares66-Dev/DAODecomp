class NxActor;
extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace ECBase {
template <class T>
class ECDynArray {
public:
    T* m_first;
    T* m_last;
    T* m_end;
    static T s_default;
    __forceinline unsigned int size() const { return m_first == 0 ? 0 : (unsigned int)(m_last - m_first); }
    __forceinline T& at(unsigned int i)
    {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(m_first + i);
    }
    __forceinline T& operator[](unsigned int i)
    {
        if (i < size())
            return at(i);
        return s_default;
    }
};
}

namespace Physics {
class PhysicsActor {
public:
    NxActor* GetNxActor(unsigned int index);
    int pad0[4];
    ECBase::ECDynArray<NxActor*> actors;
};
}

// FUNCTION: 0x0081E920
NxActor* Physics::PhysicsActor::GetNxActor(unsigned int index)
{
    if (actors.size() > index)
        return actors[index];
    return 0;
}
