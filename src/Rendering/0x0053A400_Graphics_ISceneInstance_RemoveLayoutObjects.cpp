extern "C" void __cdecl _invalid_parameter_noinfo();
namespace GraphicsStructures {
class Object;
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& At(unsigned i) {
        if (i < size()) return (*this)[i];
        return s_default;
    }
    T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    void DeleteAll(bool deleteElements);
};
}

class IRoomLayout {
public:
    ECBase::ECDynArray<GraphicsStructures::Object*>* GetSceneObjectVector();
    void NoOp(); // Folded Stub::NoOp.
};



namespace Graphics {
class ISceneInstance {
public:
    void RemoveObject(GraphicsStructures::Object* obj, bool flag);
    void RemoveLayoutObjects(IRoomLayout* roomLayout);
};
}

// FUNCTION: 0x0053A400
void Graphics::ISceneInstance::RemoveLayoutObjects(IRoomLayout* roomLayout)
{
    if (roomLayout != 0) {
        ECBase::ECDynArray<GraphicsStructures::Object*>* vec =
            roomLayout->GetSceneObjectVector();
        unsigned n = vec->size();
        for (unsigned i = 0; i < n; ++i) {
            if (vec->At(i) != 0) {
                RemoveObject(vec->At(i), false);
            }
        }
        ECBase::ECDynArray<void*>* raw = (ECBase::ECDynArray<void*>*)vec;
        raw->DeleteAll(false);
        roomLayout->NoOp();
    }
}



