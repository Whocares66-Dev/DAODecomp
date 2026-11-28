#pragma once
#include <windows.h>
#include <xmmintrin.h>
#include <string>
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
struct FloatyVec
{
    FloatyVec() : x(0.0f), y(0.0f), z(0.0f)
    {
    }
    float x, y, z, w;
};
class Floaty
{
  public:
    Floaty();
    virtual ~Floaty() throw();
    virtual void Init(bool announce, void *obj, unsigned int id);
    virtual bool IsKind(int kind) = 0;
    virtual bool HasStyle(int style);
    virtual void Update(float dt);
    virtual void SetMessage();
    virtual void SetIcon(const std::wstring *name);
    virtual void OnSignalDamage(void *creature);
    void QueueCreate(int symbolId);
    void QueueDestroy();
    void Show();
    void Hide();
    char pad_0004[12];
    void *unk10;
    unsigned int unk14;
    bool unk18;
    float unk1C;
    bool unk20, unk21, unk22;
    int unk24, unk28, unk2C;
    FloatyVec unk30;
    Vector3 unk40;
    // the exe zeroes the three words with integer stores (a float zero would go
    // through fldz)
    __forceinline void ClearUnk40()
    {
        int *w = reinterpret_cast<int *>(&unk40);
        w[0] = 0;
        w[1] = 0;
        w[2] = 0;
    }
};
