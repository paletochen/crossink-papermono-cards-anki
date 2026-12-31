#include "LockScreensActivity.h"

#include <GfxRenderer.h>
#include <I18n.h>

#include <cstdio>
#include <string>

#include "MappedInputManager.h"
#include "activities/ActivityManager.h"
#include "components/TouchHeaderBackButton.h"
#include "components/UITheme.h"
#include "fontIds.h"

void LockScreensActivity::onEnter() {
  Activity::onEnter();
  requestUpdate();
}

std::string LockScreensActivity::itemLabel(const int index) const {
  const char* url = SETTINGS.lockScreenCardUrl[index];
  char label[40];
  if (url[0] == '\0') {
    snprintf(label, sizeof(label), "%s %d - %s", tr(STR_LOCK_SCREEN_CARD), index + 1, tr(STR_LOCK_SCREEN_CARD_EMPTY));
    return label;
  }

  // Name the card after the last path segment of its URL, so
  // ".../weather.bmp?units=metric" reads as "Weather" with nothing to set up.
  std::string name = url;
  const size_t query = name.find_first_of("?#");
  if (query != std::string::npos) name.resize(query);
  const size_t lastSlash = name.rfind('/');
  name = lastSlash == std::string::npos ? std::string() : name.substr(lastSlash + 1);
  const size_t dot = name.rfind('.');
  if (dot != std::string::npos) name.resize(dot);
  if (name.empty()) {
    snprintf(label, sizeof(label), "%s %d", tr(STR_LOCK_SCREEN_CARD), index + 1);
    return label;
  }
  name[0] = static_cast<char>(toupper(static_cast<unsigned char>(name[0])));
  return name;
}

void LockScreensActivity::loop() {
#if CROSSINK_APP_CAP_TOUCH
  if (TouchHeaderBackButton::wasTapped(mappedInput, renderer, tr(STR_LOCK_SCREENS))) {
    finish();
    return;
  }
  int touchedIndex = -1;
  if (mappedInput.wasItemTouchedDown(touchedIndex) && touchedIndex >= 0 && touchedIndex < ITEM_COUNT) {
    if (selectorIndex != touchedIndex) {
      selectorIndex = touchedIndex;
      requestUpdate();
    }
    return;
  }
  if (mappedInput.wasItemTapped(touchedIndex) && touchedIndex >= 0 && touchedIndex < ITEM_COUNT) {
    selectorIndex = touchedIndex;
    activityManager.goToLockScreenCard(static_cast<uint8_t>(selectorIndex));
    return;
  }
#endif

  buttonNavigator.onNext([this] {
    selectorIndex = ButtonNavigator::nextIndex(selectorIndex, ITEM_COUNT);
    requestUpdate();
  });
  buttonNavigator.onPrevious([this] {
    selectorIndex = ButtonNavigator::previousIndex(selectorIndex, ITEM_COUNT);
    requestUpdate();
  });

  if (mappedInput.wasReleased(MappedInputManager::Button::Confirm)) {
    activityManager.goToLockScreenCard(static_cast<uint8_t>(selectorIndex));
  }

  if (mappedInput.wasPressed(MappedInputManager::Button::Back)) {
    finish();
  }
}

void LockScreensActivity::render(RenderLock&&) {
  const auto& metrics = UITheme::getInstance().getMetrics();
  const auto pageWidth = renderer.getScreenWidth();
  const auto pageHeight = renderer.getScreenHeight();

  renderer.clearScreen();
  const Rect header = TouchHeaderBackButton::headerRect(renderer, mappedInput);
  if (mappedInput.hasTouchHardware()) {
    TouchHeaderBackButton::draw(renderer, header, tr(STR_LOCK_SCREENS), false);
  } else {
    GUI.drawHeader(renderer, header, tr(STR_LOCK_SCREENS));
  }

  for (int i = 0; i < ITEM_COUNT; ++i) {
    labelCache[i] = itemLabel(i);
  }

  const int contentTop = TouchHeaderBackButton::contentTop(renderer, mappedInput) + metrics.verticalSpacing;
  GUI.drawButtonMenu(
      renderer, Rect{0, contentTop, pageWidth, pageHeight - (contentTop + metrics.buttonHintsHeight)}, ITEM_COUNT,
      selectorIndex, [this](int index) { return labelCache[index].c_str(); }, [](int) { return UIIcon::Image; });

  const auto labels = mappedInput.mapLabels(tr(STR_BACK), tr(STR_SELECT), tr(STR_DIR_UP), tr(STR_DIR_DOWN));
  GUI.drawButtonHints(renderer, labels.btn1, labels.btn2, labels.btn3, labels.btn4);

  renderer.displayBuffer();
}
