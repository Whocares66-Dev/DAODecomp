namespace ECBase { class ECString { public: bool EqualsNoCase(ECString* other); }; }
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : last - first; }
    bool empty() const { return size() == 0; }
    class iterator {
    public:
        T* ptr;
        iterator(T* p) : ptr(p) {}
        iterator(const iterator& other) : ptr(other.ptr) {}
        T& operator*() const { return *ptr; }
    };
    iterator begin() { return iterator(first); }
    T* data() {
        iterator it = begin();
        if (!empty()) {
        if (it.ptr > last) _invalid_parameter_noinfo();
        if (it.ptr >= last) _invalid_parameter_noinfo();
        return &*it;
        } else return 0;
    }
};
}
namespace GraphicsStructures {
class SpeedTreeModel { public: int pad0[0x1c8/4]; ECBase::ECString name; };
class SpeedTreeLibrary {
public:
    int pad0[0x1f4/4];
    std::vector<SpeedTreeModel*> models;
    SpeedTreeModel* FindModelByName(const ECBase::ECString& name);
};
}
// FUNCTION: 0x00532E60
GraphicsStructures::SpeedTreeModel* GraphicsStructures::SpeedTreeLibrary::FindModelByName(const ECBase::ECString& name) {
    unsigned count = models.size();
    SpeedTreeModel** base = models.data();
    for (unsigned i = 0; i < count; ++i) {
        ECBase::ECString* modelName = &base[i]->name;
        if (modelName->EqualsNoCase(const_cast<ECBase::ECString*>(&name))) return base[i];
    }
    return 0;
}




