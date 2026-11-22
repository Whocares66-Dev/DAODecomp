extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    T* unused; T* first; T* last; T* capacity;
    vector(unsigned int);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    class iterator {
    public:
        vector* owner; T* ptr;
        iterator(T* p, vector* v) : owner(v), ptr(p) {
            if (!(v && v->first <= p && p <= v->last)) _invalid_parameter_noinfo();
        }
        T& operator*() const {
            if (!owner) _invalid_parameter_noinfo();
            if (!(ptr < owner->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
        iterator& operator++() {
            if (!owner) _invalid_parameter_noinfo();
            if (!(ptr < owner->last)) _invalid_parameter_noinfo();
            ++ptr; return *this;
        }
        bool operator!=(const iterator& o) const {
            if (!(owner && owner == o.owner)) _invalid_parameter_noinfo();
            return ptr != o.ptr;
        }
    };
    iterator begin() { return iterator(first, this); }
    iterator end() { return iterator(last, this); }
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    T& operator[](unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
#include <math.h>
#include <xmmintrin.h>

struct Vec4 { float x, y, z, w; };

class SoundManager {
public:
    static SoundManager* Get();
    bool SetListenerPosition(float* camera, float* player);
    bool FlushListenerPosition();
    void SetListenerOrientationFromQuat(float* quat);
    void Update(int mode, float dt);
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetPosition(void* outPosition);
    void* GetOrientation(void* outQuaternion);
    void Advance(float dt, float t, bool playAll);
    void UpdateRoom();

    char pad0[0x20];
    int room;
    char pad1[0x64 - 0x24];
    float fov;
    char pad2[0xd0 - 0x68];
    __m128 stepStartPosition;
    char pad3[0x162 - 0xe0];
    bool movedThisStep;
};
}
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

class CutscenePlayer {
public:
    char pad0[0xc];
    float clock;
    char pad1[0x94 - 0x10];
    int state;
    char pad2[0x1c8 - 0x98];
    ECBase::ECDynArray<EC::Cutscene::Actor*> actors;
    EC::Cutscene::Actor* cameraActor;

    void SetView(void* position, void* orientation, float fov);
    void CollectStepTimes(float prevTime, std::vector<float>& outTimes);
    void UpdateLodPositions(float t);
    void Step(float dt, bool playAll);
};

// FUNCTION: 0x007DD4C0
void CutscenePlayer::Step(float dt, bool playAll)
{
    unsigned int i;
    __declspec(align(16)) struct { Vec4 start; Vec4 current; } positions;

    for (i = 0; i < actors.size(); ++i) {
        actors[i]->movedThisStep = false;
        EC::Cutscene::Actor** pa = &actors[i];
        EC::Cutscene::Actor** pd = &actors[i];
        float* pos = (float*)(*pa)->GetPosition(&positions.current);
        (*pd)->stepStartPosition = *(__m128*)pos;
    }

    std::vector<float> times((unsigned int)0);
    CollectStepTimes(dt, times);
    float prev = clock - dt;
    std::vector<float>::iterator it = times.begin();
    while (it != times.end()) {
        for (i = 0; i < actors.size(); ++i) {
            actors[i]->Advance(*it - prev, *it, playAll);
        }
        prev = *it;
        ++it;
    }

    if (cameraActor != 0) {
        float fov = cameraActor->fov;
        SetView(cameraActor->GetPosition(&positions.start), cameraActor->GetOrientation(&positions.current), fov);
        SoundManager::Get()->SetListenerPosition((float*)cameraActor->GetPosition(&positions.current), 0);
        SoundManager::Get()->SetListenerOrientationFromQuat((float*)cameraActor->GetOrientation(&positions.current));
        if (state == 5) {
            SoundManager::Get()->FlushListenerPosition();
            SoundManager::Get()->Update(5, dt);
        }
    }

    i = 0;
    while (i < actors.size()) {
        EC::Cutscene::Actor* a = actors[i];
        if (a->room == -1) { a->UpdateRoom(); ++i; continue; } else {
            positions.start.x = a->stepStartPosition.m128_f32[0];
            positions.start.y = a->stepStartPosition.m128_f32[1];
            positions.start.z = a->stepStartPosition.m128_f32[2];
            actors[i]->GetPosition(&positions.current);
            float dx = positions.start.x - positions.current.x;
            float dy = positions.start.y - positions.current.y;
            float dz = positions.start.z - positions.current.z;
            if (fabs(dx) > 0.001f && fabs(dy) > 0.001f &&
                fabs(dz) > 0.001f) {
                a->UpdateRoom();
            }
        }
        ++i;
    }
    UpdateLodPositions(clock);
}


