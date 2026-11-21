#include "../../include/Messages/PostedMessage.h"

inline void* operator new(unsigned int, void* where) { return where; }
void operator delete(void*, void*);

// FUNCTION: 0x004D7FB0
void Messages::PostedMessage::CopyPostedMessage(Messages::PostedMessage* volatile dst, const Messages::PostedMessage* src) {
    new (dst) Messages::PostedMessage(*src);
}
