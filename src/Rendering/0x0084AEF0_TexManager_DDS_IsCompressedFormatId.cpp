namespace TexManager {
struct DDS {
    static bool IsCompressedFormatId(unsigned int formatId);
};
}

// FUNCTION: 0x0084AEF0
bool __cdecl TexManager::DDS::IsCompressedFormatId(unsigned int formatId)
{
    if (formatId == 0 || formatId == 1 || formatId == 2 || formatId == 9)
        return true;
    return false;
}
