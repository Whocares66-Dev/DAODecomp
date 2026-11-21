extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    void* allocator;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned int Count() const { if (!first) return 0; return (unsigned int)(last-first); }
    __forceinline T& operator[](unsigned int i) {
        if (!(i < Count())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < this->Count()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}
namespace EC { namespace Cutscene {
class Actor {
public:
    class Action {
    public:
        virtual ~Action();
        virtual void Update(float, float);
        virtual void Reset();
        virtual void Stop();
    };
    void StopActions();
    int pad0[0x518 / 4];
    ECBase::ECDynArray<Action*> actions;
};
} }
// FUNCTION: 0x007D0B20
void EC::Cutscene::Actor::StopActions()
{
    unsigned int i = 0; while (i < actions.Count()) { actions[i]->Stop(); ++i; }
}

