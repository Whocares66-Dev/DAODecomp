#include <string.h>

struct ActionInfo { unsigned code; const char* name; unsigned type; };
extern ActionInfo DAT_00C18380[];
void __cdecl FUN_0092FCD0(void*, const char*, ...);
struct ActionData { const unsigned char* bytes; };

__forceinline unsigned ReadWord(const unsigned char* data)
{
    return (unsigned(data[1]) << 8) | data[0];
}
__forceinline unsigned ReadDword(const unsigned char* data)
{
    return (((unsigned(data[3]) << 8) | data[2]) << 8 | data[1]) << 8 | data[0];
}

__forceinline unsigned ReadWordAt(const unsigned char* data, int& i) { unsigned value = (unsigned(data[i + 4]) << 8) | data[i + 3]; i += 2; return value; }

__forceinline unsigned ReadDwordAt(const unsigned char* data, int& i) { unsigned value = (((unsigned(data[i + 6]) << 8) | data[i + 5]) << 8 | data[i + 4]) << 8 | data[i + 3]; i += 4; return value; }

__forceinline unsigned char FlagBit(unsigned short flags, unsigned bit) { return (unsigned char)((flags >> bit) & 1); }

__forceinline unsigned short ReadFlagsAt(const unsigned char* data, int& i) { unsigned short value = (unsigned(data[i + 4]) << 8) | data[i + 3]; i += 2; return value; }

__forceinline const char* ReadStringAt(int& i, const unsigned char* data) { const char* text = (const char*)(data + i + 3); i += strlen(text) + 1; return text; }

// Looks up an action byte and prints its name and decoded operands.
// FUNCTION: 0x009310B0
void __fastcall FUN_009310B0(void* self, void*, const unsigned char* data)
{
    unsigned code = *data;
    ActionInfo* found = 0;
    ActionInfo* p = DAT_00C18380;
    for (;;) {
        if (p->code == code) found = p;
        if (!p->code) break;
        ++p;
    }
    unsigned type = 2;
    if (!found) FUN_0092FCD0(self, "<unknown>[0x%02X]", code);
    else {
        FUN_0092FCD0(self, "%-15s", found->name);
        type = found->type;
    }
    if (code & 0x80) {
        int length = ReadWord(data + 1);
        if (type == 2) {
            for (int i = 0; i < length; ++i)
                FUN_0092FCD0(self, " 0x%02X", data[i + 3]);
        } else if (type == 1) {
            FUN_0092FCD0(self, " \"");
            for (int i = 0; i < length; ++i)
                FUN_0092FCD0(self, "%c", data[i + 3]);
            FUN_0092FCD0(self, "\"\n");
            return;
        } else if (type == 3) {
            FUN_0092FCD0(self, " %d\n", data[3]);
            return;
        } else if (type == 4) {
            FUN_0092FCD0(self, " %d\n", ReadWord(data + 3));
            return;
        } else if (type == 5) {
            unsigned value = ReadWord(data + 3);
            if (value & 0x8000) value |= 0xffff8000;
            FUN_0092FCD0(self, " %d\n", value);
            return;
        } else if (type == 6) {
            FUN_0092FCD0(self, "\n");
            int i = 0;
            while (i < length) {
                unsigned valueType = data[i + 3];
                ++i;
                FUN_0092FCD0(self, "\t\t");
                if (valueType == 0) {
                    FUN_0092FCD0(self, "\"");
                    while (data[i + 3]) {
                        FUN_0092FCD0(self, "%c", data[i + 3]);
                        ++i;
                    }
                    ++i;
                    FUN_0092FCD0(self, "\"\n");
                } else if (valueType == 1) {
                    unsigned bits = *(const unsigned*)(data + i + 3);
                    float value = *(float*)&bits;
                    i += 4;
                    FUN_0092FCD0(self, "(Float) %f\n", value);
                } else if (valueType == 2) {
                    FUN_0092FCD0(self, "NULL\n");
                } else if (valueType == 3) {
                    FUN_0092FCD0(self, "undef\n");
                } else if (valueType == 4) {
                    unsigned value = data[i + 3];
                    ++i;
                    FUN_0092FCD0(self, "reg[%d]\n", value);
                } else if (valueType == 5) {
                    unsigned value = data[i + 3];
                    ++i;
                    FUN_0092FCD0(self, "bool(%d)\n", value);
                } else if (valueType == 6) {
                    union { double value; unsigned words[2]; } number;
                    number.words[1] = *(const unsigned*)(data + i + 3);
                    number.words[0] = *(const unsigned*)(data + i + 7);
                    i += 8;
                    FUN_0092FCD0(self, "(double) %f\n", number.value);
                } else if (valueType == 7) {
                    unsigned value = ReadDwordAt(data, i);
                    FUN_0092FCD0(self, "(int) %d\n", value);
                } else if (valueType == 8) {
                    unsigned value = data[i + 3];
                    ++i;
                    FUN_0092FCD0(self, "DictLookup[%d]\n", value);
                } else if (valueType == 9) {
                    unsigned value = ReadWordAt(data, i);
                    FUN_0092FCD0(self, "DictLookupLg[%d]\n", value);
                }
            }
            return;
        } else if (type == 7) {
            int count = ReadWord(data + 3);
            int i = 2;
            FUN_0092FCD0(self, " [%d]\n", count);
            for (int n = 0; n < count; ++n) {
                FUN_0092FCD0(self, "\t\t");
                FUN_0092FCD0(self, "\"");
                while (data[i + 3]) {
                    if (i >= length) {
                        FUN_0092FCD0(self, "<disasm error -- length exceeded>\n");
                        break;
                    }
                    FUN_0092FCD0(self, "%c", data[i + 3]);
                    ++i;
                }
                FUN_0092FCD0(self, "\"\n");
                ++i;
            }
            return;
        } else if (type == 9) {
            int i = 0;
            const char* name = (const char*)(data + 3);
            i += strlen(name) + 1;
            int count = ReadWordAt(data, i);
            unsigned registers = data[i + 3];
            ++i;
            FUN_0092FCD0(self, "\n\t\tname = '%s', ArgCount = %d, RegCount = %d\n", name, count, registers);
            unsigned short flags = ReadFlagsAt(data, i);
            FUN_0092FCD0(self, "\t\t        pg = %d\n\t\t        pp = %d\n\t\t        pr = %d\n\t\tss = %d, ps = %d\n\t\tsa = %d, pa = %d\n\t\tst = %d, pt = %d\n",
                FlagBit(flags, 8), FlagBit(flags, 7), FlagBit(flags, 6),
                FlagBit(flags, 5), FlagBit(flags, 4), FlagBit(flags, 3),
                FlagBit(flags, 2), FlagBit(flags, 1), FlagBit(flags, 0));
            for (int arg = 0; arg < count; ++arg) {
                unsigned reg = data[i + 3];
                ++i;
                const char* argName = (const char*)(data + i + 3);
                i += strlen(argName) + 1;
                FUN_0092FCD0(self, "\t\targ[%d] - reg[%d] - '%s'\n", arg, reg, argName);
            }
            FUN_0092FCD0(self, "\t\tfunction length = %d\n", ReadWord(data + i + 3));
            return;
        } else if (type == 8) {
            int i = 0;
            const char* name = (const char*)(data + 3);
            i += strlen(name) + 1;
            int count = ReadWordAt(data, i);
            FUN_0092FCD0(self, "\n\t\tname = '%s', ArgCount = %d\n", name, count);
            for (int arg = 0; arg < count; ++arg) {
                const char* argName = ReadStringAt(i, data);
                FUN_0092FCD0(self, "\t\targ[%d] - '%s'\n", arg, argName);
            }
            FUN_0092FCD0(self, "\t\tfunction length = %d\n", ReadWord(data + i + 3));
            return;
        } else {
            return;
        }
    }
    FUN_0092FCD0(self, "\n");
}
