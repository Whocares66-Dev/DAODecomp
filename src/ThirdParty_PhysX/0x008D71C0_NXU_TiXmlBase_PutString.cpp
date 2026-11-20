extern int DAT_00C3EC58;
void __cdecl operator_delete(void*);
namespace NXU {
class TiXmlString {
public:
    struct Rep { unsigned size; unsigned capacity; char str[1]; };
    Rep* rep_;
    TiXmlString() : rep_((Rep*)&DAT_00C3EC58) {}
    ~TiXmlString() { if (rep_ != (Rep*)&DAT_00C3EC58) operator_delete(rep_); }
    TiXmlString& append(const char*, unsigned);
    unsigned length() const { return rep_->size; }
    const char* c_str() const { return rep_->str; }
};
class TiXmlBase {
public:
    static void PutString(const TiXmlString&, TiXmlString*);
    static void PutString(const TiXmlString&, TiXmlString&);
};
}
// FUNCTION: 0x008D71C0
void NXU::TiXmlBase::PutString(const TiXmlString& str, TiXmlString& out)
{
    TiXmlString tmp;
    PutString(str, &tmp);
    out.append(tmp.c_str(), tmp.length());
}
