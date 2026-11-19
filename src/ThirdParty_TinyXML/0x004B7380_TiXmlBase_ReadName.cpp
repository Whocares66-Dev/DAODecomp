int FUN_004B7120(int c, int encoding);
int FUN_004B7140(int c, int encoding);

extern char DAT_00adff52[];

namespace NXU {

class TiXmlString {
public:
    int pad[5];
    TiXmlString& assign(const char* str, unsigned len);
};

class TiXmlBase {
public:
    virtual ~TiXmlBase();
    virtual void Print() = 0;
    virtual void Parse() = 0;
    virtual void StreamOut() = 0;
    static const char* ReadName(const char* p, TiXmlString* name, int encoding);
};

}

// FUNCTION: 0x004B7380
const char* NXU::TiXmlBase::ReadName(const char* p, NXU::TiXmlString* name, int encoding)
{
    name->assign(DAT_00adff52, 0);
    if (p) {
        int c0 = (unsigned char)*p;
        if ((char)c0 != 0 && (FUN_004B7120(c0, encoding) || *p == '_')) {
            const char* start = p;
            do {
                int c = (unsigned char)*p;
                if ((char)c == 0) {
                    break;
                }
                if (FUN_004B7140(c, encoding) == 0 && *p != '_' && *p != '-' &&
                    *p != '.' && *p != ':') {
                    break;
                }
                ++p;
            } while (p != 0);
            if ((int)(p - start) > 0) {
                name->assign(start, (unsigned)(p - start));
            }
            return p;
        }
    }
    return 0;
}
