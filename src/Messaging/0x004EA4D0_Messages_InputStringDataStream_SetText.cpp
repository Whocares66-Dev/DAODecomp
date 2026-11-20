#include <sstream>
#include <string>
namespace Messages {
class DataStream {
public:
 virtual ~DataStream() {}
};
class InputStringDataStream : public DataStream {
public:
 std::wstringstream InputStringDataStream_data;
 virtual ~InputStringDataStream();
 void SetText(const std::wstring* text);
};

// FUNCTION: 0x004EA4D0
void InputStringDataStream::SetText(const std::wstring* text) {
    InputStringDataStream_data.str(text->c_str());
}
}
