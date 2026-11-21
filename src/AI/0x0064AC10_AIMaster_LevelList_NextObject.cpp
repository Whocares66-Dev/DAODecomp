extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;

    __forceinline unsigned size() const {
        return first == 0 ? 0 : last - first;
    }

    __forceinline T& operator[](unsigned pos) {
        if (pos >= size())
            _invalid_parameter_noinfo();
        return first[pos];
    }
};
}

namespace ECBase {
template<class T>
struct ECDynArray : public std::vector<T> {
    static T s_default;

    __forceinline T& operator[](unsigned pos) {
        if (pos < this->size())
            return std::vector<T>::operator[](pos);
        return s_default;
    }
};
}

class CGameObject;
class CClientExoApp {
public:
    CGameObject* GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class CCObject;
class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(unsigned int id);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual CCObject* vf18();
};

class AIMaster {
public:
    class LevelList {
    public:
        CCObject* NextObject();
        ECBase::ECDynArray<unsigned int> objectIds;
        int cursor;
    };
};

// FUNCTION: 0x0064AC10 AIMaster::LevelList::NextObject
CCObject* AIMaster::LevelList::NextObject()
{
    int count = objectIds.size();
    if (count != 0) {
        ++cursor;
        if (cursor >= static_cast<int>(objectIds.size())) {
            cursor = 0;
        }
        unsigned int id = objectIds[cursor];
        CClientExoApp* app = g_clientExoApp;
        CGameObject* obj = app->GetGameObjectById(id);
        if (obj && obj->vf18()) {
            return obj->vf18();
        }
    }
    return 0;
}
