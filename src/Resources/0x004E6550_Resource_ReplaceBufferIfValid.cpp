// Candidate for 0x004E6550 Resource::ReplaceBufferIfValid.

class Resource {
public:
    bool ReplaceBuffer(unsigned int a, unsigned int b, unsigned int c);
    static bool __stdcall ReplaceBufferIfValid(Resource* resource, unsigned int a, unsigned int b, unsigned int c);
};

// FUNCTION: 0x004E6550
bool __stdcall Resource::ReplaceBufferIfValid(Resource* resource, unsigned int a, unsigned int b, unsigned int c) {
    if (resource != 0) {
        return resource->ReplaceBuffer(a, b, c);
    }
    return false;
}
