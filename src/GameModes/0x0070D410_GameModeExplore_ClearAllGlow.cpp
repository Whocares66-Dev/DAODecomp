// Candidate for 0x0070D410 GameModeExplore::ClearAllGlow.
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    unsigned int unk0;
    T* first;
    T* last;
    T* end;
    unsigned int size();
    int count() const { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned int n) {
        if (!(n < (unsigned int)count())) _invalid_parameter_noinfo();
        return *(first + n);
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T* At(unsigned int index) {
        if (this->first != 0) {
            if (index < (unsigned int)this->count()) {
                return &(*this)[index];
            }
        }
        return &s_default;
    }
};
}

class CCArea {
public:
    char pad0[0x690];
    ECBase::ECDynArray<unsigned int> objectIds;
};

class CCObject {
public:
    CCArea* Area();
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

CCObject* GetControlledCreature();
extern CClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    void ClearAllGlow();
};

// FUNCTION: 0x0070D410
void GameModeExplore::ClearAllGlow()
{
    CCObject* obj = GetControlledCreature();
    if (obj != 0)
    {
        CCArea* area = obj->Area();
        if (area != 0)
        {
            for (unsigned int i = 0; i < area->objectIds.size(); ++i)
            {
                void* other = (void*)g_clientExoApp->GetObjectById(*area->objectIds.At(i));
                if (other != 0)
                {
                    void** vt = *(void***)other;
                    ((void (__thiscall*)(void*, int))vt[0x1b8 / 4])(other, 0);
                }
            }
        }
    }
}
