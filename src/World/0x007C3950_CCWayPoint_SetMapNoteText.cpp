namespace std {
struct wstring {
    char pad[0x18];
    ~wstring();
};
}

class LocString {
public:
    void SetText(const wchar_t* text);
};

struct TlkText {
    std::wstring text;
    int extra;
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
    virtual void SetFromArg(void* arg);
    LocString* GetAddress_0xC();
};

class CCWayPoint {
public:
    char pad0[0x44c];
    MapNoteAttr mapNote;
    void SetMapNoteText(TlkText arg);
};

// FUNCTION: 0x007C3950
void CCWayPoint::SetMapNoteText(TlkText arg)
{
    mapNote.GetAddress_0xC()->SetText((const wchar_t*)&arg);
    mapNote.slot9();
}
