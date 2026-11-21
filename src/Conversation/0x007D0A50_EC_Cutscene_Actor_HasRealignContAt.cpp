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
 class Action { public:
 virtual ~Action(); float start, stop; unsigned char type, category; Actor* actor; int firstFrame; void* curves[4]; char pad28[9]; unsigned char unk31;
 };
 int pad0[0x518/4];
 ECBase::ECDynArray<Action*> actions;
 bool HasRealignContAt(float time);
};
}}
// FUNCTION: 0x007D0A50
bool EC::Cutscene::Actor::HasRealignContAt(float time) {
 unsigned i=0; for (;;) { if (i >= actions.Count()) return false;
  if (actions[i]->type == 0x1c) {
   Action* a=actions[i];
   if (a->unk31 && a->start <= time + 0.0001 && a->stop >= time - 0.0001) return true;
  }
 ++i; }
 return false;
}
