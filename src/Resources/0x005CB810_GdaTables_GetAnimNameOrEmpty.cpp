class GdaTables {
public:
    static void* GetAnimName(unsigned int animId, unsigned char* flag);
    static void* GetAnimNameOrEmpty(unsigned int animId);
};

// FUNCTION: 0x005CB810
void* GdaTables::GetAnimNameOrEmpty(unsigned int animId)
{
    unsigned char local;
    return GetAnimName(animId, &local);
}
