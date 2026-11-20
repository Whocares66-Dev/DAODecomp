namespace std {
template<class T> class vector {
public:
    void push_back(const T& value);
};
}

namespace GUI {
class GeneralScoreboardEntry;
}

class ScoreSub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetValue(int v);
    __forceinline void Set(const int& v) { SetValue(v); }
};

class Stub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void Run();
    std::vector<GUI::GeneralScoreboardEntry*>* GetAddress_0xC();
};

namespace GUI {
class GeneralScoreboardEntry {
public:
    int pad0[0x58 / 4];
    ScoreSub s58;
    int pad5c[(0x80 - 0x5c) / 4];
    ScoreSub s80;
    int pad84[(0x90 - 0x84) / 4];
    ScoreSub s90;
    int pad94[(0xa0 - 0x94) / 4];
    ScoreSub sa0;
    int padA4[(0xb0 - 0xa4) / 4];
    ScoreSub sb0;
    int padB4[(0xc0 - 0xb4) / 4];
    ScoreSub sc0;
    int padC4[(0xd0 - 0xc4) / 4];
    GeneralScoreboardEntry();
};

class GUIGeneralScoreboard {
public:
    int pad0[0xc0 / 4];
    Stub list;
    void ForScript_AddGeneralScoreboardEntry(int a1, int a2, int a3, int a4, int a5, int a6);
    __forceinline void AddEntry(GeneralScoreboardEntry* e, int a1, int a2, int a3, int a4, int a5, int a6)
    {
        GeneralScoreboardEntry* item = e;
        e->s58.SetValue(a1);
        e->s80.SetValue(a2);
        e->s90.SetValue(a3);
        e->sa0.SetValue(a4);
        e->sb0.SetValue(a5);
        e->sc0.SetValue(a6);
        list.GetAddress_0xC()->push_back(item);
        list.Run();
    }
};

// FUNCTION: 0x0072D860
void GUIGeneralScoreboard::ForScript_AddGeneralScoreboardEntry(int a1, int a2, int a3, int a4, int a5, int a6)
{
    AddEntry(new GeneralScoreboardEntry(), a1, a2, a3, a4, a5, a6);
}
}
