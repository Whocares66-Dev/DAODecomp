// Internal helper called only from
// GraphicsStructures::MeshChunkXMLBuilder::Finish (0x00581BE0), which has
// 16-byte-aligned stack locals (so VC8 keeps ebx for stack alignment and passes
// count on the stack).

namespace GraphicsStructures
{

// FUNCTION: 0x0057F6D0
static void FindIndexRange16(const unsigned short *indices, unsigned int count, unsigned int &minIndex,
                             unsigned int &maxIndex)
{
    for (unsigned int i = 0; i < count; ++i)
    {
        if (indices[i] < minIndex)
        {
            minIndex = indices[i];
        }
        if (indices[i] > maxIndex)
        {
            maxIndex = indices[i];
        }
    }
}

// Emitter modeling MeshChunkXMLBuilder::Finish's 16-byte-aligned frame so VC8
// chooses the exe's custom CC.
void Emit_FindIndexRange16(const unsigned short *indices, unsigned int count, unsigned int &minIndex,
                           unsigned int &maxIndex)
{
    __declspec(align(16)) volatile int alignedFrame[4];
    alignedFrame[0] = 0;
    FindIndexRange16(indices, count, minIndex, maxIndex);
}

} // namespace GraphicsStructures
