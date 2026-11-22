#include "NXU/TiXmlString.h"  // verified class header (tools/adopt.py)
int FUN_004B7120(int c, int encoding);
int FUN_004B7140(int c, int encoding);

namespace NXU {

class TiXmlBase {
public:
    virtual ~TiXmlBase();
    virtual void Print() = 0;
    virtual void Parse() = 0;
    virtual void StreamOut() = 0;
    static const char* ReadName(const char* p, TiXmlString* name, int encoding);
};

}

// FUNCTION: 0x008DE5A0
const char* NXU::TiXmlBase::ReadName(const char* p, NXU::TiXmlString* name, int encoding)
{
    name->assign("", 0);
    name->reserve(0x20);
    if (p) {
        int c0 = (unsigned char)*p;
        if ((char)c0 != 0 && (FUN_004B7120(c0, encoding) || *p == '_')) {
            do {
                int c = (unsigned char)*p;
                if ((char)c == 0) {
                    return p;
                }
                if (FUN_004B7140(c, encoding) == 0 && *p != '_' && *p != '-' &&
                    *p != '.' && *p != ':') {
                    break;
                }
                char ch = *p;
                name->append(&ch, 1);
                ++p;
            } while (p != 0);
            return p;
        }
    }
    return 0;
}
