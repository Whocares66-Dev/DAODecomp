#include <deque>
namespace Messages {
struct PostedMessage {
    int unk0, unk4;
    PostedMessage();
    PostedMessage(const PostedMessage&);
};
}
// FUNCTION: 0x004D8BE0 std::deque<Messages::PostedMessage>::push_back
template class std::deque<Messages::PostedMessage>;
