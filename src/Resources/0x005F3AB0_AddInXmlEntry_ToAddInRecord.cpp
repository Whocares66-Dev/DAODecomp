extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std
{
struct wstring
{
    int unk0;
    wchar_t buffer[8];
    unsigned int size;
    unsigned int capacity;
    wstring();
    ~wstring();
    wstring &operator=(const wstring &);
};
template <class T> struct vector
{
    int unk0;
    T *first;
    T *last;
    T *end;
    static T s_default;
    void push_back(const T &);
    __forceinline unsigned size() const
    {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    __forceinline T &operator[](unsigned i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T &At(unsigned i)
    {
        if (i < size())
            return (*this)[i];
        return s_default;
    }
};
} // namespace std
namespace ECBase
{
struct ECString : std::wstring
{
    using std::wstring::operator=;
    std::wstring Trim(const wchar_t *);
    ECString *Assign(const wchar_t *);
};
} // namespace ECBase
struct String
{
    char pad[32];
    long WideToLongSigned();
};
struct LocString
{
    int id;
    int unk4;
    std::wstring text;
    int unk24;
    LocString(unsigned int);
    std::wstring &GetText();
};
namespace Online
{
struct EntitlementInfo
{
    char data[64];
};
} // namespace Online
struct PrereqItem
{
    char data[64];
};
struct AddInRecord
{
    std::wstring a[12];
    int unk150, unk154, unk158;
    char unk15c, unk15d, unk15e, pad15f;
    char pad160[16];
    int unk170;
    char pad174[8];
    std::wstring b[10];
    std::vector<PrereqItem> prereqs;
};
struct AddInsManager
{
    bool SetModuleTalkTable(const std::wstring &, int, bool);
};
struct AddInXmlEntry
{
    char pad0[0x30];
    ECBase::ECString s30, s4c, s68, s84, sa0, sbc, sd8, sf4, s110, s12c, s148, s164;
    String s180;
    int unk1a0, unk1a4;
    char unk1a8, unk1a9, unk1aa, pad1ab;
    int unk1ac, unk1b0;
    std::wstring s1b4, s1d0, s1ec, s208, s224, s240, s25c, s278, s294, s2b0;
    std::vector<Online::EntitlementInfo> prereqs;
    unsigned int ids[6];

    void ToAddInRecord(AddInRecord *);
};
extern wchar_t DAT_00aec320[];
// FUNCTION: 0x005F3AB0
void AddInXmlEntry::ToAddInRecord(AddInRecord *out_record)
{
    out_record->a[1] = s30.Trim(DAT_00aec320);
    std::wstring *name = &out_record->a[1];
    out_record->unk154 = unk1a0;
    if (!unk1b0)
    {
        ((AddInsManager *)this)->SetModuleTalkTable(*name, out_record->unk154, true);
        std::wstring text;
        if (ids[0] > 0)
        {
            text = LocString(ids[0]).GetText();
            if (text.size)
                s68 = text;
        }
        if (ids[1] > 0)
        {
            text = LocString(ids[1]).GetText();
            if (text.size)
                s84 = text;
        }
        if (ids[2] > 0)
        {
            text = LocString(ids[2]).GetText();
            if (text.size)
                sbc = text;
        }
        if (ids[3] > 0)
        {
            text = LocString(ids[3]).GetText();
            if (text.size)
                sd8 = text;
        }
        if (ids[4] > 0)
        {
            text = LocString(ids[4]).GetText();
            if (text.size)
                sf4 = text;
        }
        if (ids[5] > 0)
        {
            text = LocString(ids[5]).GetText();
            if (text.size)
                s164 = text;
        }
    }
    if (!sa0.size)
        ((ECBase::ECString &)out_record->a[4]).Assign(L"DefaultAddIn");
    else
        out_record->a[4] = sa0.Trim(DAT_00aec320);
    out_record->a[0] = s4c.Trim(DAT_00aec320);
    out_record->a[2] = s68.Trim(DAT_00aec320);
    out_record->a[3] = s84.Trim(DAT_00aec320);
    out_record->a[5] = sbc.Trim(DAT_00aec320);
    out_record->a[6] = sd8.Trim(DAT_00aec320);
    out_record->a[7] = sf4.Trim(DAT_00aec320);
    out_record->a[8] = s110.Trim(DAT_00aec320);
    out_record->a[9] = s12c;
    out_record->a[10] = s148;
    out_record->a[11] = s164;
    out_record->unk150 = s180.WideToLongSigned();
    out_record->unk15d = unk1a9;
    out_record->unk170 = unk1ac;
    out_record->unk15c = unk1a8;
    out_record->unk15e = unk1aa;
    out_record->b[0] = s1b4;
    out_record->b[1] = s1d0;
    out_record->b[2] = s1ec;
    out_record->b[3] = s208;
    out_record->b[4] = s224;
    out_record->b[5] = s240;
    out_record->b[6] = s25c;
    out_record->b[7] = s278;
    out_record->b[8] = s294;
    out_record->b[9] = s2b0;
    for (unsigned i = 0; i < prereqs.size(); ++i)
        out_record->prereqs.push_back((const PrereqItem &)prereqs.At(i));
    if (!unk1b0)
        ((AddInsManager *)this)->SetModuleTalkTable(*name, out_record->unk154, false);
}
