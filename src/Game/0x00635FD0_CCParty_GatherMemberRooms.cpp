extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + n);
    }
    void push_back(const T& v);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& operator[](unsigned int i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

class CCObject {
public:
    void UpdateRoom();
    char pad0[0x150];
    unsigned int roomId;
};

class CCCreature : public CCObject {
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

class Core {
public:
    int VectorIndexOf(unsigned int* value);
};

extern CClientExoApp* g_clientExoApp;

class CCParty {
public:
    int pad0[0x234 / 4];
    ECBase::ECDynArray<unsigned int> activePartyIds;
    void GatherMemberRooms(std::vector<unsigned int>* out, bool flag);
};

// FUNCTION: 0x00635FD0
void CCParty::GatherMemberRooms(std::vector<unsigned int>* out, bool flag)
{
    unsigned int count = activePartyIds.size();
    for (unsigned int i = 0; i < count; ++i) {
        CCCreature* c = g_clientExoApp->GetCreatureById(activePartyIds[i]);
        if (c != 0) {
            if (flag) {
                c->UpdateRoom();
            }
            unsigned int room = c->roomId;
            if (room != 0xffffffff && ((Core*)out)->VectorIndexOf(&room) == -1) {
                out->push_back(room);
            }
        }
    }
}
