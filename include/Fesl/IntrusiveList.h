#pragma once
namespace Fesl { class TxnPacket; }

namespace Fesl
{

// Each node starts with a next pointer followed by the caller-sized payload.
// The list header is three words (count, head, tail) in 0x00420D60-0x00420E20.
class IntrusiveList
{
  public:
    IntrusiveList();                    // 0x0041CAF0
    void Clear();                       // 0x00420D60
    Fesl::TxnPacket *Append(unsigned payloadSize); // 0x00420DC0
    void PopFront();                    // 0x00420E20

    void ReleaseAll(); // 0x00425620

    __forceinline int Size() const
    {
        return count;
    }
    __forceinline void *Front() const
    {
        return count ? head + 1 : 0;
    }

  private:
    struct Node
    {
        Node *next;
    };

    int count;
    Node *head;
    Node *tail;
};

typedef char IntrusiveList_size[sizeof(IntrusiveList) == 0xC ? 1 : -1];

} // namespace Fesl
