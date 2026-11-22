#include <deque>
namespace Messages {
struct Message { virtual void f0(); virtual Message* Clone(); virtual void f2(); virtual void f3(); virtual void Destroy(int); };
struct PostedMessage { unsigned unk0; Message* unk4; ~PostedMessage() { Message* p = unk4; if (p) p->Destroy(1); } };
}
// Erases a range of posted messages from the deque.
// FUNCTION: 0x004D86C0 std::deque<Messages::PostedMessage>::erase
template class std::deque<Messages::PostedMessage>;
