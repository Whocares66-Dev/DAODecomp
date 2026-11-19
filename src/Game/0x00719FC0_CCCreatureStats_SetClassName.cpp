#include <LocString.h>


class CRules {
public:
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
};

extern CRules* g_rules;

class TlkStringAttr {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Set(const LocString& value);
};

class CCCreatureStats {
public:
    char pad0[0x7c];
    TlkStringAttr className;
    void SetClassName(int classId);
};

// FUNCTION: 0x00719FC0
void CCCreatureStats::SetClassName(int classId) {
    unsigned int id = 0;
    if (g_rules->GetInt(3, classId, 0x3273f70d, (int*)&id) == true) {
        className.Set(LocString(id));
    }
}
