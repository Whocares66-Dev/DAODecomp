#pragma once
// Umbra::Library: umbra.dll's start-up class, imported by the exe. Both members
// are static import thunks:
//   ?exit@Library@Umbra@@SAXXZ   static void exit()   thunk 0x00A1C6E4, import
//   slot 0x00ADA79C
//   ?init@Library@Umbra@@SAXW4MatrixFormat@LibraryDefs@2@W4Configuration@42@PAVServices@42@@Z
//       static void init(LibraryDefs::MatrixFormat, LibraryDefs::Configuration,
//       LibraryDefs::Services*) thunk 0x00A1C6EA, import slot 0x00ADA7E0. The
//       exe's one call (Renderer::InitUmbra, 0x0045B4D0) passes 0, 1 and its
//       Renderer::EclipseUmbraServices; the enumerators' names are not in the
//       exe, so the two enums are declared empty.
// Library is only ever used through these statics; nothing of its layout is
// visible.
namespace Umbra {
namespace LibraryDefs {
enum MatrixFormat {};
enum Configuration {};
class Services;
} // namespace LibraryDefs

class Library {
public:
  static void exit(); // 0x00A1C6E4 (imported)
  static void init(LibraryDefs::MatrixFormat matrixFormat,
                   LibraryDefs::Configuration configuration,
                   LibraryDefs::Services *services); // 0x00A1C6EA (imported)
};
} // namespace Umbra
