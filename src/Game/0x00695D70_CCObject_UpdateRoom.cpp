#include <xmmintrin.h>

class CCArea {
public:
    int RoomAt(void* point);
};

struct Vec4 { float x, y, z, w; };

class CCObject {
public:
    virtual void vs0(); virtual void vs1(); virtual void vs2(); virtual void vs3(); virtual void vs4();
    virtual void vs5(); virtual void vs6(); virtual void vs7(); virtual void vs8(); virtual void vs9();
    virtual void vs10(); virtual void vs11(); virtual void vs12(); virtual void vs13(); virtual void vs14();
    virtual void vs15(); virtual void vs16(); virtual void vs17(); virtual void vs18(); virtual void vs19();
    virtual void vs20(); virtual void vs21(); virtual void vs22(); virtual void vs23(); virtual void vs24();
    virtual void vs25(); virtual void vs26(); virtual void vs27(); virtual void vs28(); virtual void vs29();
    virtual void vs30(); virtual void vs31(); virtual void vs32(); virtual void vs33(); virtual void vs34();
    virtual void vs35(); virtual void vs36(); virtual void vs37(); virtual void vs38(); virtual void vs39();
    virtual CCArea* GetArea();
    virtual void vs41(); virtual void vs42(); virtual void vs43(); virtual void vs44(); virtual void vs45();
    virtual void vs46(); virtual void vs47(); virtual void vs48(); virtual void vs49(); virtual void vs50();
    virtual void vs51(); virtual void vs52(); virtual void vs53(); virtual void vs54(); virtual void vs55();
    virtual void vs56(); virtual void vs57(); virtual void vs58(); virtual void vs59(); virtual void vs60();
    virtual void vs61(); virtual void vs62(); virtual void vs63(); virtual void vs64(); virtual void vs65();
    virtual void vs66(); virtual void vs67(); virtual void vs68(); virtual void vs69(); virtual void vs70();
    virtual void vs71(); virtual void vs72(); virtual void vs73(); virtual void vs74(); virtual void vs75();
    virtual void vs76(); virtual void vs77(); virtual void vs78(); virtual void vs79(); virtual void vs80();
    virtual void vs81(); virtual void vs82(); virtual void vs83(); virtual void vs84(); virtual void vs85();
    virtual void vs86(); virtual void vs87(); virtual void vs88(); virtual void vs89(); virtual void vs90();
    virtual void vs91(); virtual void vs92(); virtual void vs93(); virtual void vs94(); virtual void vs95();
    virtual void vs96(); virtual void vs97(); virtual void vs98(); virtual void vs99(); virtual void vs100();
    virtual void vs101(); virtual void vs102(); virtual void vs103(); virtual void vs104(); virtual void vs105();
    virtual void vs106(); virtual void vs107();
    virtual float GetHeight(int a);

    int pad0[0x44];
    __m128 position;
    void SetRoom(int room);
    void UpdateRoom();
};

// FUNCTION: 0x00695D70
void CCObject::UpdateRoom()
{
    int room = 0;
    CCArea* area = GetArea();
    if (area != 0) {
        Vec4 off;
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = GetHeight(0);
        __m128 s = _mm_add_ps(position, *(__m128*)&off);
        Vec4 p;
        *(__m128*)&p = s;
        room = area->RoomAt(&p);
    }
    SetRoom(room);
}
