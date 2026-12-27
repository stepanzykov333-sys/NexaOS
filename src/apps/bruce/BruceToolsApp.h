#pragma once

#include <Arduino.h>
#include <stdint.h>

// Bruce Tools is hosted by nexaOS. It must not define Arduino setup()/loop().
// The host application manager owns scheduling and calls these lifecycle methods.

enum class BruceFeatureState : uint8_t {
  NotImplemented,
  Unavailable,
  Ready,
  Running,
  Error
};

struct BruceFeatureInfo {
  const char* id;
  const char* title;
  const char* requiredHardware;
  BruceFeatureState state;
};

class BruceToolsApp {
public:
  bool begin();
  void handleInput(int8_t direction, bool okPressed, bool backPressed);
  void update(uint32_t now);
  void render();
  void end();

  int8_t selectedIndex() const { return selected_; }
  bool isOpen() const { return open_; }

private:
  static constexpr uint8_t kFeatureCount = 8;
  int8_t selected_ = 0;
  bool open_ = false;
};
