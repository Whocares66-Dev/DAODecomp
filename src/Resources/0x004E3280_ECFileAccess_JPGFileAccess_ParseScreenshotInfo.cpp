#include "ECFileAccess/JPGFileAccess.h"
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x004E3280
void ECFileAccess::JPGFileAccess::ParseScreenshotInfo(ECBase::ECString* text)
{
    imageText.entries.clear();

    ECBase::ECDynArray<ECBase::ECString> records(0);
    text->Split(L"~", &records);
    if (records.size() < 2) {
        records.Clear(false);
        text->Split(L"\x00a7", &records);
    }

    ECBase::ECDynArray<ECBase::ECString> fields(0);
    for (unsigned int i = 0; i < records.size(); ++i) {
        records[i].Split(L"^", &fields);
        if (fields.size() != 2) {
            fields.Clear(false);
            records[i].Split(L"\x00ab", &fields);
        }
        if (fields.size() > 1) {
            imageText.entries[fields[0]] = fields[1];
        }
        fields.Clear(false);
    }
}
