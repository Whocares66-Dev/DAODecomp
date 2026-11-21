// Candidate for 0x00641700 GameModeController::ClearRequests. Check: python tools/daocheck.py <this file>

extern "C" void __cdecl _invalid_parameter_noinfo();

class GameModeData {
public:
    virtual void FreeContents();
    virtual ~GameModeData();
};

struct GameModeRequest {
    int mode;
    int filedInMode;
    int force;
    GameModeData* data;
    __forceinline void FreeData() {
        if (data) {
            data->FreeContents();
            if (data) {
                delete data;
                data = 0;
            }
        }
    }
};

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
    __forceinline unsigned size() const {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    __forceinline T& at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return at(i);
        return s_default;
    }
    void clear(bool freeStorage);
};
}

class GameModeController {
public:
    char pad0[0x9c];
    std::vector<GameModeRequest> requestQueue;
    void ClearRequests();
};

// FUNCTION: 0x00641700
void GameModeController::ClearRequests() {
    for (unsigned i = 0; i < requestQueue.size(); ++i) {
        requestQueue[i].FreeData();
    }
    requestQueue.clear(false);
}
