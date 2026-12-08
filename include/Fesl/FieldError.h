#pragma once

namespace Fesl
{

// One invalid field of a failed login or account reply. 0x00433F90 and 0x004346A0 read the reply's errorContainer
// into up to 32 of these (the name copied to the FESL heap, then the error code) and pass the array with its count
// to the listeners' OnAuthFailed / OnLoginFailed; OnlineFeatures::GetFeslErrorText (0x00475BF0) and GetErrorMessage
// (0x0047A7F0) word each entry by its error code and name.
struct FieldError
{
    const char *GetName() const; // inline, defined in OnlineFeatures.cpp

    const char *name; // +0x0
    int error;        // +0x4
};

} // namespace Fesl
