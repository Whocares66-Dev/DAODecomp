#include <sstream>
namespace Messages {
class DataStream {
public:
 virtual ~DataStream() {}
};
class InputStringDataStream : public DataStream {
public:
 std::wstringstream InputStringDataStream_data;
 virtual ~InputStringDataStream();
};
// FUNCTION: 0x004EA3C0
InputStringDataStream::~InputStringDataStream() {}
}
