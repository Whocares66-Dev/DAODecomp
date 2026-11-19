namespace ECMemory {

void* operator_new(unsigned int size);
void* Reallocate(void* ptr, unsigned int size);

// FUNCTION: 0x004136A0
void* __cdecl ReallocateOrAllocate(void* ptr, unsigned int size)
{
    if (ptr == 0) {
        return operator_new(size);
    }
    return Reallocate(ptr, size);
}

}
