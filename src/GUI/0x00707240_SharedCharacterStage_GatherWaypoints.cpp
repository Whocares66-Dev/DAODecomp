extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    void _Tidy() throw();
    ~vector() { ((vector<void*>*)this)->_Tidy(); }
    void push_back(const T& value);
    unsigned int size() { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) {
        T* p = first + i;
        _ReadWriteBarrier();
        return *p;
    }
};
}
namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
    ECDynArray(const ECDynArray& other);
};
}
class CCWayPoint;
class CClientExoApp {
public:
    CCWayPoint* GetWayPointById(int id);
};
extern CClientExoApp* g_clientExoApp;
class SharedCharacterStage {
public:
    char pad0[0x690];
    ECBase::ECDynArray<unsigned int> waypoints;
    char pad1[0x6ec - 0x690 - sizeof(ECBase::ECDynArray<unsigned int>)];
    std::vector<CCWayPoint*> objects;
    void GatherWaypoints();
};
// FUNCTION: 0x00707240
void SharedCharacterStage::GatherWaypoints()
{
    ECBase::ECDynArray<unsigned int> ids = waypoints;
    for (unsigned int i = 0; i < ids.size(); ++i) {
        CCWayPoint* wp = g_clientExoApp->GetWayPointById(ids[i]);
        if (wp != 0) {
            objects.push_back(wp);
        }
    }
}
