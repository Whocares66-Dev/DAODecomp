namespace DirtySDK {
extern unsigned char DAT_00AE5C50[];
extern unsigned char DAT_00ADFF52[];
extern char g_tagFieldSeparator;
extern int g_tagFieldSeparatorEnabled;

// FUNCTION: 0x00443FC0
unsigned char* TagFieldReserve(unsigned char* record, int size, const unsigned char* volatile nameArg, int length)
{
    struct { int nameLength; int hasName; } field;
    field.hasName = 1;
    unsigned char* p = record;
    const unsigned char* name = nameArg;
    if (!record)
        return 0;
    if (*record == '=')
        return 0;
    if (!name) {
        *record = 0;
        name = DAT_00ADFF52;
        field.hasName = 0;
    }

    for (field.nameLength = 0; name[field.nameLength]; ++field.nameLength) {
        if (*p)
            ++p;
    }

    for (; *p; ++p) {
        if (*p != '=')
            continue;
        if (p[-1] <= ' ')
            return 0;
        unsigned char* start = p - field.nameLength;
        if (start != record && start[-1] > ' ')
            continue;
        const unsigned char* q = name;
        while (DAT_00AE5C50[*start] == DAT_00AE5C50[*q]) {
            ++start;
            ++q;
        }
        if (!*q)
            break;
    }

    if (*p) {
        unsigned char* scan = p;
        unsigned char* space = 0;
        while (*scan >= ' ') {
            if (*scan == ' ')
                space = scan;
            else if (*scan == '=' && space) {
                scan = space;
                break;
            }
            ++scan;
        }
        if (*scan < ' ') {
            do {
                if (!*scan)
                    break;
                ++scan;
            } while (*scan < ' ');
        }
        p -= field.nameLength;
        while ((*p = *scan) != 0) {
            ++p;
            ++scan;
        }
    }

    int sep;
    if (p == record || p[-1] < ' ' || p[-1] == g_tagFieldSeparator)
        sep = 0;
    else
        sep = 1;
    if (size - (p - record) < g_tagFieldSeparatorEnabled + sep + field.nameLength + 2 + length)
        return 0;
    if (sep)
        *p++ = g_tagFieldSeparator;
    while (*name)
        *p++ = *name++;
    if (field.hasName)
        *p++ = '=';
    *p = 0;
    return p;
}
}
