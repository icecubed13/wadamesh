// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <cstring>

namespace WifiProfilePolicy {
constexpr int kSlotCount = 16;
constexpr int kStorageFull = -2;
// Existing SSIDs may always be updated. Never evict a different saved network.
inline int chooseSlotWithoutEviction(int existing, int freeSlot) {
  if (existing >= 0 && existing < kSlotCount) return existing;
  if (freeSlot >= 0 && freeSlot < kSlotCount) return freeSlot;
  return kStorageFull;
}
// Keep legacy wn0...wn7 keys intact; new slots are wn8...wnf.
template <std::size_t N>
inline bool key(int index, char field, char (&out)[N]) {
  static_assert(N >= 5, "Wi-Fi key buffer too small");
  out[0] = '\0';
  if (index < 0 || index >= kSlotCount) return false;
  if (field != 's' && field != 'p' && field != 'f' && field != 'r') return false;
  out[0] = 'w'; out[1] = 'n';
  out[2] = "0123456789abcdef"[index];
  out[3] = field; out[4] = '\0';
  return true;
}
inline bool keepPassword(const char* ssid, const char* entered, bool used, const char* storedSsid) {
  return ssid && ssid[0] && (!entered || !entered[0]) && used &&
         storedSsid && std::strcmp(ssid, storedSsid) == 0;
}
}
