namespace TexManager {
struct DDS {
    static bool IsCubeMap(const unsigned int* caps);
};
}

// FUNCTION: 0x0084B070
bool __cdecl TexManager::DDS::IsCubeMap(const unsigned int* caps)
{
    if ((caps[0] & 8) != 0)
    {
        unsigned int f = caps[1];
        if ((f & 0x200) != 0 && (f & 0x400) != 0 && (f & 0x800) != 0 && (f & 0x1000) != 0 &&
            (f & 0x2000) != 0 && (f & 0x4000) != 0 && (f & 0x8000) != 0)
            return true;
    }
    return false;
}
