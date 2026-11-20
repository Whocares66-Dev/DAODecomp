extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    vector(const vector& other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void push_back(const T& value);
    unsigned int size() { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) {
        T* p = first + i;
        // Preserve the separate element address calculation before the load.
        _ReadWriteBarrier();
        return *p;
    }
};
}

class CClientExoApp {
public:
    int GetWayPointById(int id);
};

extern CClientExoApp* g_clientExoApp;

class SharedCharacterStage {
public:
    char pad0[0x690];
    std::vector<unsigned int> waypoints;
    char pad1[0x6ec - 0x690 - sizeof(std::vector<unsigned int>)];
    std::vector<unsigned int> objects;
    void GatherWaypoints();
};

// FUNCTION: 0x00707240
void SharedCharacterStage::GatherWaypoints()
{
    std::vector<unsigned int> ids = waypoints;
    for (unsigned int i = 0; i < ids.size(); ++i) {
        unsigned int wp = (unsigned int)g_clientExoApp->GetWayPointById(ids[i]);
        if (wp != 0) {
            objects.push_back(wp);
        }
    }
}
