// SPDX-License-Identifier: GPL-3.0-or-later
#include <cassert>
#include <cstring>
#include "../variants/thinknode_m9/M9CaseMode.h"
int main() {
  M9CaseMode mode;
  using Mode = M9CaseMode::Mode;
  assert(mode.apply('a') == 'a');
  mode.toggleNextUpper();
  assert(mode.apply('!') == '!');
  assert(mode.apply(0xB4) == 0xB4);
  assert(mode.mode() == Mode::NextUpper);
  assert(mode.apply('a') == 'A');
  assert(mode.apply('b') == 'b');
  mode.toggleNextUpper();
  assert(mode.apply('Z') == 'Z');
  assert(mode.mode() == Mode::Normal);
  mode.toggleCaps();
  assert(mode.apply('a') == 'A');
  assert(mode.apply('z') == 'Z');
  assert(mode.apply('B') == 'B');
  assert(mode.apply('1') == '1');
  assert(mode.apply(0x88) == 0x88);
  mode.toggleNextUpper();
  assert(mode.mode() == Mode::CapsLock);
  mode.toggleCaps();
  assert(mode.apply('c') == 'c');
  mode.toggleNextUpper();
  mode.toggleNextUpper();
  assert(mode.apply('d') == 'd');
  mode.toggleCaps();
  mode.reset();
  assert(mode.mode() == Mode::Normal);
  assert(std::strcmp(mode.label(), "abc") == 0);
  mode.cycle(); assert(std::strcmp(mode.label(), "Abc") == 0);
  assert(mode.apply('!') == '!' && mode.mode() == Mode::NextUpper);
  mode.cycle(); assert(std::strcmp(mode.label(), "ABC") == 0);
  assert(mode.apply('a') == 'A' && mode.apply('b') == 'B');
  mode.cycle(); assert(std::strcmp(mode.label(), "abc") == 0);
  mode.cycle(); assert(mode.apply('a') == 'A');
  assert(std::strcmp(mode.label(), "abc") == 0);
}
