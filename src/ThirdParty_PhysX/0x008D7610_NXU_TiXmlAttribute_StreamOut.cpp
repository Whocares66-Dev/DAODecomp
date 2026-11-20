namespace NXU {
extern unsigned DAT_00b39a60;
class TiXmlString {
public:
    struct Rep { unsigned size; unsigned capacity; char data[1]; };
    Rep* rep;
    TiXmlString& append(const char*, unsigned);
    unsigned find(char ch) const {
        if (rep->size > 0) {
            const char* p = rep->data;
            while (*p) {
                if (*p == ch) return p - rep->data;
                ++p;
            }
        }
        return DAT_00b39a60;
    }
};
class TiXmlBase {
public:
    static void PutString(const TiXmlString&, TiXmlString&);
    char pad[0x14];
};
class TiXmlAttribute : public TiXmlBase {
public:
    TiXmlString name, value;
    void StreamOut(TiXmlString* out);
};
}
// FUNCTION: 0x008D7610
void NXU::TiXmlAttribute::StreamOut(TiXmlString* out)
{
    if (value.find('"') != DAT_00b39a60) {
        PutString(name, *out);
        out->append("=", 1);
        out->append("'", 1);
        PutString(value, *out);
        out->append("'", 1);
    } else {
        PutString(name, *out);
        out->append("=", 1);
        out->append("\"", 1);
        PutString(value, *out);
        out->append("\"", 1);
    }
}
