#pragma once
#include <windows.h>
#include <xmmintrin.h>
#include <string>
namespace Math { class __declspec(align(16)) Vector4f { public: float x,y,z,w; static float __cdecl Distance(void*,void*); }; }
class Vector3 { public: float x,y,z; bool NotEquals3(void*); Vector3& operator=(int value) { *(int*)&x = value; return *this; } };
struct FloatyVec { FloatyVec() : x(0.0f), y(0.0f), z(0.0f) {} float x,y,z,w; };
class Floaty {
public:
    Floaty();
    virtual ~Floaty() throw();
    virtual void Init(bool announce, void* obj, unsigned int id);
    virtual bool IsKind(int kind) = 0;
    virtual bool HasStyle(int style);
    virtual void Update(float dt);
    virtual void SetMessage();
    virtual void SetIcon(const std::wstring* name);
    virtual void OnSignalDamage(void* creature);
    void QueueCreate(int symbolId);
    void QueueDestroy();
    void Show();
    void Hide();
    char pad_0004[12];
    void* unk10;
    unsigned int unk14;
    bool unk18;
    float unk1C;
    bool unk20, unk21, unk22;
    int unk24, unk28, unk2C;
    FloatyVec unk30;
    union { Vector3 unk40; struct { int unk40x, unk44, unk48; }; };
};

