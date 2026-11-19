void __cdecl _invalid_parameter_noinfo();

namespace ObjectNodeEmitterBlueprint {
struct Attachment {
    int pad[9];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* begin();
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    int pad0;
    T* first;
    T* last;
};
}

// FUNCTION: 0x005484F0
void* ECBase::ECDynArray<ObjectNodeEmitterBlueprint::Attachment>::begin()
{
    ObjectNodeEmitterBlueprint::Attachment* p = first;
    if (p != 0) {
        if (size() != 0) {
            if (p > last) {
                _invalid_parameter_noinfo();
            }
            if (p >= last) {
                _invalid_parameter_noinfo();
            }
            return p;
        }
    }
    return 0;
}
