// Candidate for 0x009D8820 FUN_009D8820. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ChunkedByteBuffer {
public:
    unsigned int m_size;        // +0x00: element count; low 12 bits = index inside a chunk
    unsigned int m_chunkCount;  // +0x04
    unsigned int m_pad08;       // +0x08
    unsigned char** m_chunks;   // +0x0C: chunk table
    void FUN_009D79A0(unsigned int chunkIndex);
    void Push(const unsigned char* p);
};

// FUNCTION: 0x009D8820
void ChunkedByteBuffer::Push(const unsigned char* p)
{
    unsigned int idx = m_size >> 0xc;
    if (idx >= m_chunkCount) {
        FUN_009D79A0(idx);
    }
    m_chunks[idx][m_size & 0xfff] = *p;
    m_size = m_size + 1;
}
