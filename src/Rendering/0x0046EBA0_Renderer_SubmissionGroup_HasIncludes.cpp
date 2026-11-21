void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int proxy;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const { return first == 0 ? 0 : last-first; }
    __forceinline T* data() {
        if (size() != 0) {
            T* p = first;
            if (p > last) _invalid_parameter_noinfo();
            if (p >= last) _invalid_parameter_noinfo();
            return p;
        }
        return 0;
    }
};
}
namespace Renderer {
class SubmissionClass { public: bool HasIncludes(); };
class SubmissionGroup {
public:
    std::vector<SubmissionClass*> unk0;
    bool HasIncludes();
};
}
// FUNCTION: 0x0046EBA0
bool Renderer::SubmissionGroup::HasIncludes()
{
    unsigned count = unk0.size();
    SubmissionClass** begin = unk0.data();
    for (unsigned i=0; i<count; ++i) {
        if (begin[i]->HasIncludes()) return true;
    }
    return false;
}
