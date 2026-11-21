void __cdecl _invalid_parameter_noinfo();
namespace Graphics {
class IBaseObject { public: virtual ~IBaseObject(); };
class ISceneInstance { public: void RemoveObject(void*, bool); };
}
namespace std {
template<class T> struct vector {
    int unk0; T* first; T* last; T* limit;
    struct iterator {
        vector* owner; T* ptr;
        iterator(T* p, vector* v) {
            if (!(v != 0 && v->first <= p && p <= v->last)) _invalid_parameter_noinfo();
            owner=v; ptr=p;
        }
        iterator& operator+=(int n) {
            if (!owner) _invalid_parameter_noinfo();
            if (!(ptr+n <= owner->last && ptr+n >= owner->first)) _invalid_parameter_noinfo();
            ptr += n; return *this;
        }
        iterator& operator-=(int n) { return *this += -n; }
        iterator operator-(int n) const { iterator temp=*this; return temp -= n; }
        T& operator*() const {
            if (!owner) _invalid_parameter_noinfo();
            if (!(ptr < owner->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
    };
    __forceinline int size() const { return first == 0 ? 0 : ((char*)last-(char*)first)>>2; }
    __forceinline iterator begin() { return iterator(first,this); }
    __forceinline iterator end() { return iterator(last,this); }
    __forceinline T& front() { return *begin(); }
    __forceinline T& back() { return *(end()-1); }
    __forceinline T* data_begin() { return size() ? &front() : 0; }
    __forceinline T* data_end() { return size() ? &back()+1 : 0; }
};
}
namespace Eclipse {
class IGraphicsInternal {
public:
    int unk0;
    std::vector<Graphics::IBaseObject*> objects;
    char pad14[0x58-0x14];
    Graphics::ISceneInstance* field58;
    bool DestroyRegisteredObjects();
};
}
// FUNCTION: 0x00528B00
bool Eclipse::IGraphicsInternal::DestroyRegisteredObjects() {
    Graphics::IBaseObject** it = objects.data_begin();
    while (it != objects.data_end()) {
        field58->RemoveObject(*it, false);
        delete *it;
        ++it;
    }
    return true;
}
