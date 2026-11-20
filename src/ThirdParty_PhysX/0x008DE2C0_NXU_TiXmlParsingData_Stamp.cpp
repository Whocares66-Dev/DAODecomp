// FUNCTION: 0x008DE2C0
extern const int DAT_00B39A68[];

struct TiXmlCursor {
    int row;
    int col;
};

class TiXmlParsingData {
public:
    void Stamp(const char* now, int encoding);
    TiXmlCursor cursor;
    const char* stamp;
    int tabsize;
};

void TiXmlParsingData::Stamp(const char* now, int encoding)
{
    if (tabsize >= 1) {
        int row = cursor.row;
        int col = cursor.col;
        const unsigned char* p = (const unsigned char*)stamp;
        const unsigned char* end = (const unsigned char*)now;
        while (p < end) {
            switch (*p) {
            case 0:
                goto done;
            case 13:
                row++;
                col = 0;
                p++;
                if (*p == 10)
                    p++;
                break;
            case 10:
                row++;
                col = 0;
                p++;
                if (*p == 13)
                    p++;
                break;
            case 9:
                p++;
                col = (col / tabsize + 1) * tabsize;
                break;
            case 0xef:
                if (encoding != 1) {
                    p++;
                    col++;
                    break;
                }
                if (p[1] != 0 && p[2] != 0) {
                    if (p[1] == 0xbb && p[2] == 0xbf) {
                        p += 3;
                    } else if (p[1] == 0xbf && p[2] == 0xbe) {
                        p += 3;
                    } else if (p[1] == 0xbf && p[2] == 0xbf) {
                        p += 3;
                    } else {
                        p += 3;
                        col++;
                    }
                }
                break;
            default:
                if (encoding == 1) {
                    int n = DAT_00B39A68[*p];
                    if (n == 0)
                        n = 1;
                    p += n;
                } else {
                    p++;
                }
                col++;
                break;
            }
        }
        cursor.row = row;
        cursor.col = col;
        stamp = (const char*)p;
    }
done:
    return;
}
