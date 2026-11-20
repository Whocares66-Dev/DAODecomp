void __cdecl _invalid_parameter_noinfo();

class CCObject;

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    void Clear(int all);
    void push_back(const T& value);
};
template<> class ECDynArray<unsigned int> {
public:
    unsigned int* first;
    unsigned int* last;
    void Clear(int all);
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    const unsigned int& operator[](unsigned int i) const {
        if (i < size()) {
            if (!(i < size())) {
                _invalid_parameter_noinfo();
            }
            return *(first + i);
        }
        return s_default;
    }
    static unsigned int s_default;
};
}

namespace std {
template<class T> class vector {
public:
    void push_back(const T& value);
};
}

namespace SmartData {
class Attribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void NotifyObservers();
    int Get();
    void* GetAddress_0xC();
};
}

class CCObjectBase0 {
public:
    virtual void b0();
    int pad[0x6c / 4];
};

class CCSub70 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual bool IsActive();
};

class CCObject : public CCObjectBase0, public CCSub70 {
public:
    int pad1[(0x254 - 0x74) / 4];
    unsigned int areaId;
};

class CCPlayer {
public:
    unsigned int GetControlledCreatureAreaId();
};

class CClientExoApp {
public:
    int pad0[0xd0 / 4];
    CCPlayer* player;
    CCObject* GetObjectById(unsigned int id);
};

class CClientOptions {
public:
    int pad0[0xa8 / 4];
    SmartData::Attribute field_a8;
};

extern CClientOptions* g_ClientOptions;
extern CClientExoApp* g_clientExoApp;

class Journal {
public:
    int pad0[0x10c / 4];
    ECBase::ECDynArray<unsigned int> plotGiverIds;
    int pad1[(0x150 - 0x114) / 4];
    SmartData::Attribute plotGivers;
    void RebuildPlotGivers();
};

// FUNCTION: 0x006F1FE0
void Journal::RebuildPlotGivers()
{
    std::vector<CCObject*>* givers = (std::vector<CCObject*>*)plotGivers.GetAddress_0xC();
    ((ECBase::ECDynArray<unsigned int>*)givers)->Clear(0);
    if (g_ClientOptions->field_a8.Get() != 0) {
        CCPlayer* player = g_clientExoApp->player;
        if (player != 0) {
            unsigned int areaId = player->GetControlledCreatureAreaId();
            unsigned int count = plotGiverIds.size();
            for (unsigned int i = 0; i < count; ++i) {
                CCObject* obj = g_clientExoApp->GetObjectById(plotGiverIds[i]);
                if (obj != 0 && obj->areaId == areaId && obj->IsActive()) {
                    givers->push_back(obj);
                }
            }
        }
    }
    plotGivers.NotifyObservers();
}
