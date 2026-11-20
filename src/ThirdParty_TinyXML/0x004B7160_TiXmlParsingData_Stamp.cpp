// Candidate 2 for 0x004B7160 TiXmlParsingData::Stamp: TinyXML 2.5.3 source shape.

struct TiXmlCursor {
    int row;
    int col;
};

extern int DAT_00aeed98[];

class TiXmlParsingData {
public:
    void Stamp(const char* now, int encoding);
    TiXmlCursor cursor;
    const char* stamp;
    int tabsize;
};

// FUNCTION: 0x004B7160
void TiXmlParsingData::Stamp(const char* now, int encoding)
{
    if (tabsize < 1)
        return;

    int row = cursor.row;
    int col = cursor.col;
    const char* p = stamp;

    while (p < now) {
        const unsigned char* pU = (const unsigned char*)p;
        switch (*pU) {
        case 0:
            return;
        case 13:
            ++row;
            col = 0;
            ++p;
            if (*p == 10)
                ++p;
            break;
        case 10:
            ++row;
            col = 0;
            ++p;
            if (*p == 13)
                ++p;
            break;
        case 9:
            ++p;
            col = (col / tabsize + 1) * tabsize;
            break;
        case 0xef:
            if (encoding == 1) {
                if (*(p + 1) && *(p + 2)) {
                    if (*(pU + 1) == 0xbb && *(pU + 2) == 0xbf)
                        p += 3;
                    else if (*(pU + 1) == 0xbf && *(pU + 2) == 0xbe)
                        p += 3;
                    else if (*(pU + 1) == 0xbf && *(pU + 2) == 0xbf)
                        p += 3;
                    else {
                        p += 3;
                        ++col;
                    }
                }
            } else {
                ++p;
                ++col;
            }
            break;
        default:
            if (encoding == 1) {
                int step = DAT_00aeed98[*pU];
                if (step == 0)
                    step = 1;
                p += step;
                ++col;
            } else {
                ++p;
                ++col;
            }
            break;
        }
    }
    cursor.row = row;
    cursor.col = col;
    stamp = p;
}
