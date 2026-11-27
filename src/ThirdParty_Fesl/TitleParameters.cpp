// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AchievementManagerParameters.h"
#include "Fesl/AssociationManagerParameters.h"
#include "Fesl/ClubManagerParameters.h"
#include "Fesl/Debug.h"
#include "Fesl/FeslUnknown_0041F450.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/GameManagerParameters.h"
#include "Fesl/ServerInfo.h"
#include "Fesl/TitleInfo.h"
#include "Fesl/Allocator.h"
#include "Fesl/TitleParameters.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>

extern Fesl::Allocator *DAT_00C1D9E0;
extern Fesl::Debug *DAT_00C1D9E8;
extern const char DAT_00AE4158[];
extern Fesl::TitleParameters *DAT_00C1DA08;

// FUNCTION: 0x004298D0
void *Fesl::TitleParameters::GetServerInfo() { return serverInfo; }

// FUNCTION: 0x004298E0
void *Fesl::TitleParameters::GetFrameworkParameters() {
  return frameworkParameters;
}

// FUNCTION: 0x004298F0
void *Fesl::TitleParameters::GetAchievementManagerParameters() {
  return achievementManagerParameters;
}

// FUNCTION: 0x00429900
void *Fesl::TitleParameters::GetAssociationManagerParameters() {
  return associationManagerParameters;
}

// FUNCTION: 0x00429910
void *Fesl::TitleParameters::GetClubManagerParameters() {
  return clubManagerParameters;
}

// FUNCTION: 0x00429920
void *Fesl::TitleParameters::GetGameManagerParameters() {
  return gameManagerParameters;
}

// FUNCTION: 0x00429930
void *Fesl::TitleParameters::GetSubobject1D8() { return unk1D8; }

// FUNCTION: 0x004299C0
void Fesl::TitleParameters::Dump(const char *name) {
  Debug *log = DAT_00C1D9E8;
  log->Printf(0, DAT_00AE4158, name);
  log->Write("---------------------------------------\n");
  reinterpret_cast<const ServerInfo *>(serverInfo)->Dump();
  log->Write("\n");
  reinterpret_cast<const TitleInfo *>(titleInfo)->Dump();
  log->Write("\n");
  reinterpret_cast<const FrameworkParameters *>(frameworkParameters)->Dump();
  log->Write("\n");
  reinterpret_cast<const FeslUnknown_0041F450 *>(unk1D8)->Dump();
  log->Write("\n");
  reinterpret_cast<const AchievementManagerParameters *>(
      achievementManagerParameters)
      ->Dump();
  log->Write("\n");
  Debug *associationLog = DAT_00C1D9E8;
  associationLog->Write("  AssociationManagerParameters:\n");
  associationLog->Printf(0, "\tRECENT_PLAYERS_LIST:\n\t\tPresence: %s\n",
                         reinterpret_cast<const AssociationManagerParameters *>(
                             associationManagerParameters)
                                 ->HasRecentPlayersPresence()
                             ? "YES"
                             : "NO");
  log->Write("\n");
  reinterpret_cast<const ClubManagerParameters *>(clubManagerParameters)
      ->Dump();
  log->Write("\n");
  reinterpret_cast<GameManagerParameters *>(gameManagerParameters)->Dump();
  log->Write("---------------------------------------\n");
}

// Initializes the global title parameters through the Fesl allocator.
// FUNCTION: 0x0042E130
void FUN_0042E130() {
  if (!DAT_00C1DA08) {
    if (!DAT_00C1D9E0)
      printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
      memory = DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::TitleParameters), 0);
    else
      memory = malloc(sizeof(Fesl::TitleParameters));
    if (memory)
      DAT_00C1DA08 = new (memory) Fesl::TitleParameters;
    else
      DAT_00C1DA08 = 0;
  }
}
