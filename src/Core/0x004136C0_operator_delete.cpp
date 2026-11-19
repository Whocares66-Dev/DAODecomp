namespace ECMemory {
int Free();
}

int operator_delete();
// FUNCTION: 0x004136C0
int operator_delete()
{
    return ECMemory::Free();
}
