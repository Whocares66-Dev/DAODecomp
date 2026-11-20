unsigned __fastcall FUN_0097C0A0(unsigned** self, void*, unsigned** key, unsigned index);
bool __fastcall FUN_0097E140(unsigned** self, unsigned**, unsigned** key, unsigned char* value);
// Looks up a key and optionally copies its associated byte.
// FUNCTION: 0x0097EAA0
bool __fastcall FUN_0097EAA0(unsigned** self, void*, unsigned** key, unsigned char* value, bool flag)
{
    if (flag) {
        unsigned* data = *self;
        if (data) {
            unsigned hash = (*key)[4] & data[1];
            int index = FUN_0097C0A0(self, (void*)hash, key, hash);
            if (index >= 0) {
                unsigned char* entry = (unsigned char*)(data + index * 3 + 3);
                if (entry) {
                    if (value) *value = entry[4];
                    return true;
                }
            }
        }
        return false;
    }
    return FUN_0097E140(self, key, key, value);
}

