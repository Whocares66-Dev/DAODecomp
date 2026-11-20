#include <string.h>

struct FeslEnum {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11();
    virtual int First();
    virtual bool Next(int* id, char* buf, int size);

    int count;
    char name[0x20];
    char text[0x20];
    int unk48;

    void Init(int a, const char* s1, const char* s2);
};

// Initializes the two 32-byte strings and counts the entries by enumeration.
// FUNCTION: 0x0041D200
void FeslEnum::Init(int a, const char* s1, const char* s2)
{
    int id;
    int buf[0x20];
    unk48 = a;
    char* d = text;
    if (s1 == 0) *d = 0; else strncpy(d, s1, 0x20);
    d = name;
    if (s2 == 0) *d = 0; else strncpy(d, s2, 0x20);
    count = 0;
    id = First();
    while (Next(&id, (char*)buf, 0x80))
        count++;
}
