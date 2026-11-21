extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first; T* last; T* end;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(first+i); }
};
}
namespace ECBase {
template <class T> class ECDynArray : public std::vector<T> {
public:
    T& operator[](unsigned i) { if (i < size()) return std::vector<T>::operator[](i); return s_default; }
    static T s_default;
};
}
namespace Physics {
class PhysicsShape;
struct ShapeRef { PhysicsShape* ptr; ShapeRef() : ptr(0) {} PhysicsShape* Get() const { return ptr; } };
class PhysicsActor { public: ShapeRef FindShapeByName(void* name); };
class PhysicsObject { public: virtual ~PhysicsObject(); int scene; ECBase::ECDynArray<PhysicsActor*> actors; ShapeRef FindShapeByName(void* name); };
}
// FUNCTION: 0x008391A0
Physics::ShapeRef Physics::PhysicsObject::FindShapeByName(void* name) {
    ShapeRef result;
    unsigned count = actors.size();
    for (unsigned i = 0; i < count; ++i) {
        PhysicsActor*& actor = actors[i];
        result.ptr = actor->FindShapeByName(name).Get();
        if (result.ptr) break;
    }
    return result;
}
