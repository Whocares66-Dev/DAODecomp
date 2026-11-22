#include <string.h>
#include <stddef.h>
#include "TiXmlParsingData.h"  // verified class header (tools/adopt.py)
#include "TiXmlString.h"  // verified class header (tools/adopt.py)

extern const char* DAT_00BF45E0[];

inline TiXmlString& TiXmlString::operator=(const char* s) { assign(s, (size_t)strlen(s)); return *this; }





void TiXmlParsingData::Stamp(const char* pError, int encoding)
{
    cursor.row = encoding;
    cursor.col = 0;
}

class TiXmlDocument {
public:
    void SetError(int err, const char* loc, TiXmlParsingData* data, int enc);
    char pad0[0x2c];
    bool error;
    int errorId;
    TiXmlString errorDesc;
    char pad38[4];
    TiXmlCursor errorLocation;
};

// FUNCTION: 0x004B7410
void TiXmlDocument::SetError(int err, const char* loc, TiXmlParsingData* data, int enc)
{
    if (!error) {
        errorId = err;
        error = true;
        errorDesc = DAT_00BF45E0[err];
        errorLocation.col = -1;
        errorLocation.row = -1;
        if (loc && data) {
            data->Stamp(loc, enc);
            errorLocation = data->cursor;
        }
    }
}
