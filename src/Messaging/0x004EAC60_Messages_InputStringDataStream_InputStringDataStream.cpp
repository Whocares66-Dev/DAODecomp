namespace std {
template<class C> struct char_traits {};
template<class C> struct allocator {};
struct ios_base_ { int x[4]; };
template<class C, class T, class A> struct basic_stringstream : virtual ios_base_ {
    basic_stringstream(int mode);
    ~basic_stringstream();
};
}

namespace Messages {
class DataStream {
public:
    DataStream() {}
    virtual ~DataStream();
};
class InputStringDataStream : public DataStream {
public:
    InputStringDataStream();
    virtual ~InputStringDataStream();
    std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > InputStringDataStream_data;
};
}

// FUNCTION: 0x004EAC60
namespace Messages {
InputStringDataStream::InputStringDataStream() : InputStringDataStream_data(3) {
}
}
