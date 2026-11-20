namespace NXU {
struct TiXmlString {
    struct Rep { int size; int capacity; char data[1]; };
    Rep* rep_;
    TiXmlString& append(const char*, unsigned);
};
class TiXmlBase { public: static void PutString(const TiXmlString&, TiXmlString&); };
class TiXmlDeclaration {
public:
    void StreamOut(TiXmlString* out);
    char pad[0x2c];
    TiXmlString version, encoding, standalone;
};
}
// FUNCTION: 0x008D7810
void NXU::TiXmlDeclaration::StreamOut(TiXmlString* out)
{
    out->append("<?xml\t", 6);
    if (version.rep_->size) {
        out->append("version=\"", 9);
        TiXmlBase::PutString(version, *out);
        out->append("\" ", 2);
    }
    if (encoding.rep_->size) {
        out->append("encoding=\"", 10);
        TiXmlBase::PutString(encoding, *out);
        out->append("\" ", 2);
    }
    if (standalone.rep_->size) {
        out->append("standalone=\"", 12);
        TiXmlBase::PutString(standalone, *out);
        out->append("\" ", 2);
    }
    out->append("?>", 2);
}
