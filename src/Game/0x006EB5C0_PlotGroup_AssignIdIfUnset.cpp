extern unsigned short g_plotGroupLastId;

namespace std {
template<class C>
struct numpunct {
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
    virtual void setId(unsigned short id);
    unsigned short vfunction2();
};
}

class PlotGroup {
public:
    char pad0[0xd4];
    std::numpunct<wchar_t> priority;
    void AssignIdIfUnset();
};

// FUNCTION: 0x006EB5C0
void PlotGroup::AssignIdIfUnset()
{
    if (priority.vfunction2() == 0xffff) {
        g_plotGroupLastId = g_plotGroupLastId + 1;
        priority.setId(g_plotGroupLastId);
    }
}
