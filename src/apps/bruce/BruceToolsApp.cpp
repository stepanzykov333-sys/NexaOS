#include "BruceToolsApp.h"

namespace {
constexpr uint8_t kFeatureCount = 8;
}

bool BruceToolsApp::begin() {
  selected_ = 0;
  open_ = true;
  return true;
}

void BruceToolsApp::handleInput(int8_t direction, bool okPressed, bool backPressed) {
  if (!open_) return;
  if (backPressed) {
    end();
    return;
  }
  if (direction < 0 && selected_ > 0) --selected_;
  if (direction > 0 && selected_ < static_cast<int8_t>(kFeatureCount - 1)) ++selected_;

  // Feature launch is intentionally disabled until the corresponding adapter
  // and hardware probe are implemented. Never report an unported feature as ready.
  (void)okPressed;
}

void BruceToolsApp::update(uint32_t now) {
  (void)now;
  // Non-blocking feature updates will be dispatched here.
}

void BruceToolsApp::render() {
  // TODO: render through nexaOS Display Manager once its public API is finalized.
}

void BruceToolsApp::end() {
  open_ = false;
}
