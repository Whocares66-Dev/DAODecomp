// Candidate for 0x007C39C0 CCWayPoint::SetMapNoteLocString. Check: python tools/daocheck.py <this file>

namespace std {
struct wstring {
    char pad[0x18];
    ~wstring();
};
}

struct TlkLocArg {
    int w0;
    int w1;
    std::wstring text;
    int w8;
    int w9;
};

class MapNoteAttr {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void SetFromArg(TlkLocArg* arg);
};

class CCWayPoint {
public:
    char pad0[0x44c];
    MapNoteAttr mapNote;
    void SetMapNoteLocString(TlkLocArg arg);
};

// FUNCTION: 0x007C39C0
void CCWayPoint::SetMapNoteLocString(TlkLocArg arg)
{
    mapNote.SetFromArg(&arg);
}
