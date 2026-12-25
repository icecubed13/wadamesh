// SPDX-License-Identifier: GPL-3.0-or-later
#include <cassert>
#include <set>
#include <string>
#include "helpers/WifiProfilePolicy.h"
int main() {
  using namespace WifiProfilePolicy;
  std::set<std::string> keys;
  char buf[8];
  for (int i = 0; i < kSlotCount; ++i) {
    for (char field : std::string("spfr")) {
      assert(key(i, field, buf));
      assert(keys.insert(buf).second);
      if (i < 8) assert(std::string(buf) == "wn" + std::to_string(i) + field);
    }
  }
  assert(keys.size() == 64);
  assert(key(15, 'p', buf) && std::string(buf) == "wnfp");
  assert(!key(-1, 's', buf) && !buf[0]);
  assert(!key(16, 's', buf) && !buf[0]);
  assert(!key(0, 'x', buf) && !buf[0]);
  assert(keepPassword("home", "", true, "home"));
  assert(keepPassword("home", nullptr, true, "home"));
  assert(!keepPassword("guest", "", true, "home"));
  assert(!keepPassword("home", "new-password", true, "home"));
  assert(!keepPassword("home", "", false, "home"));
  assert(!keepPassword("", "", true, ""));
  assert(!keepPassword(nullptr, "", true, "home"));
}
