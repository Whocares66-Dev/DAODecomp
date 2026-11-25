#pragma once
namespace SmartData {
// the member lookup of an attribute holding an object id given explicitly (0x005D6400): GetMemberName is stdcall, the value
// unused, the index as text in a function-local string
template<class T> class ExplicitObjectIDMemberLookup {
public:
    static void* __stdcall GetMemberName(void* array, T index);
};
}
