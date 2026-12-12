#pragma once
// DirtySDK ProtoUpnp: UPnP port mapping (SSDP discovery, SOAP over ProtoHttp).
// All __cdecl. Read from the exe; the signatures were read from the
// instructions and the call sites (parameter names are descriptive). Functions
// that take values in registers (custom register conventions) cannot be declared
// in C++; they are listed at the end.

namespace DirtySDK
{

struct ProtoUpnpRef;

int __cdecl ProtoUpnpParseDeviceDescription(ProtoUpnpRef *ref);                                // 0x0044A8C0
int __cdecl ProtoUpnpControl(ProtoUpnpRef *ref, int select, int value, int value2, void *ptr); // 0x0044ADB0
void __cdecl ProtoUpnpUpdate(ProtoUpnpRef *ref);                                               // 0x0044B290
void __cdecl ProtoUpnpIdle(void *ref, unsigned int tick);                                      // 0x0044B680
ProtoUpnpRef *__cdecl ProtoUpnpCreate();                                                       // 0x0044B690
void __cdecl ProtoUpnpDestroy(ProtoUpnpRef *ref);                                              // 0x0044B7D0

// Register-convention functions (arguments in registers, set by their callers;
// not declarable):
//   0x0044A4A0 ProtoUpnpFormatInt ()
//   0x0044A4C0 ProtoUpnpSendSsdpSearch (esi)
//   0x0044A500 ProtoUpnpParseSsdpResponse (eax)
//   0x0044A620 ProtoUpnpGetHostText (eax)
//   0x0044A640 ProtoUpnpResetRequest (eax)
//   0x0044A690 ProtoUpnpPollResponse (esi)
//   0x0044A6E0 ProtoUpnpBeginSoapRequest (eax)
//   0x0044A770 ProtoUpnpAddSoapArgument (edx)
//   0x0044A7B0 ProtoUpnpEndSoapRequest (esi)
//   0x0044A7F0 ProtoUpnpSendSoapRequest (esi)
//   0x0044A840 ProtoUpnpCheckResponse (eax)
//   0x0044AC60 ProtoUpnpParseExternalAddress (edi)
//   0x0044ACD0 ProtoUpnpParsePortMappingEntry (eax)

} // namespace DirtySDK
