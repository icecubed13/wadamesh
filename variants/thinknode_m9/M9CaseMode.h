// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <stdint.h>

// Host-side case mode for the M9. The stock controller emits finished ASCII,
// not modifier events. Callers must supply an explicit UI action; never infer
// a Shift/Sym chord from typed characters. Apply only to opted-in text fields.
class M9CaseMode {
 public:
  enum class Mode : uint8_t { Normal, NextUpper, CapsLock };
  Mode mode() const { return mode_; }
  void reset() { mode_ = Mode::Normal; }
  // Explicit composer menu action; no inference from physical key sequences.
  void cycle() {
    switch (mode_) {
      case Mode::Normal: mode_ = Mode::NextUpper; break;
      case Mode::NextUpper: mode_ = Mode::CapsLock; break;
      case Mode::CapsLock: mode_ = Mode::Normal; break;
    }
  }
  const char* label() const {
    return mode_ == Mode::CapsLock ? "ABC" : mode_ == Mode::NextUpper ? "Abc" : "abc";
  }
  void toggleCaps() { mode_ = mode_ == Mode::CapsLock ? Mode::Normal : Mode::CapsLock; }
  void toggleNextUpper() {
    if (mode_ == Mode::CapsLock) return;
    mode_ = mode_ == Mode::NextUpper ? Mode::Normal : Mode::NextUpper;
  }
  // Preserve symbols, navigation sentinels and already shifted uppercase.
  // A one-shot modifier is consumed by the next ASCII letter only.
  uint8_t apply(uint8_t key) {
    const bool lower = key >= 'a' && key <= 'z';
    const bool upper = key >= 'A' && key <= 'Z';
    if (!(lower || upper) || mode_ == Mode::Normal) return key;
    if (mode_ == Mode::NextUpper) mode_ = Mode::Normal;
    return lower ? static_cast<uint8_t>(key - 'a' + 'A') : key;
  }
 private:
  Mode mode_ = Mode::Normal;
};
