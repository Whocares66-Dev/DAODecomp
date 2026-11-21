namespace std {
template<class T>
class vector {
public:
    char pad0[0x10];
    __declspec(noalias) void push_back(T const& value);
};
}

// Attribute stand-in: only the virtual slot 21 (+0x54) setter is used.
namespace ECBase { class ECString; class TlkString; }
namespace SmartData {
template<class T> class Attribute {
public:
    virtual void vf00() {}
    virtual void vf01() {}
    virtual void vf02() {}
    virtual void vf03() {}
    virtual void vf04() {}
    virtual void vf05() {}
    virtual void vf06() {}
    virtual void vf07() {}
    virtual void vf08() {}
    virtual void vf09() {}
    virtual void vf10() {}
    virtual void vf11() {}
    virtual void vf12() {}
    virtual void vf13() {}
    virtual void vf14() {}
    virtual void vf15() {}
    virtual void vf16() {}
    virtual void vf17() {}
    virtual void vf18() {}
    virtual void vf19() {}
    virtual void vf20() {}
    virtual void SetValue(const T& v);
};
}

class JournalEntry {
public:
    JournalEntry();
    char pad0[0x58];
    SmartData::Attribute<ECBase::ECString> resRef;
    char pad1[0x80 - 0x5c];
    SmartData::Attribute<ECBase::TlkString> name;
    char pad2[0xb4 - 0x84];
    SmartData::Attribute<ECBase::TlkString> description;
    char pad3[0xe8 - 0xb8];
    SmartData::Attribute<ECBase::ECString> parentPlot;
    char pad4[0x110 - 0xec];
    SmartData::Attribute<ECBase::ECString> areaTag;
    char pad5[0x180 - 0x114];
    SmartData::Attribute<ECBase::ECString> offerId;
    char pad6[0x1a8 - 0x184];
};

class Journal {
public:
    char pad0[0x90];
    std::vector<JournalEntry*> orphans;
    void AddEntry(const ECBase::ECString& a1, const ECBase::TlkString& a2, const ECBase::TlkString& a3, const ECBase::ECString& a4, const ECBase::ECString& a5, const ECBase::ECString& a6);
};

// FUNCTION: 0x006F1CF0
void Journal::AddEntry(const ECBase::ECString& a1, const ECBase::TlkString& a2, const ECBase::TlkString& a3, const ECBase::ECString& a4, const ECBase::ECString& a5, const ECBase::ECString& a6)
{
    JournalEntry* const entry = new JournalEntry();
    entry->resRef.SetValue(a1);
    entry->name.SetValue(a2);
    entry->description.SetValue(a3);
    entry->parentPlot.SetValue(a4);
    entry->areaTag.SetValue(a5);
    entry->offerId.SetValue(a6);
    orphans.push_back(entry);
}
