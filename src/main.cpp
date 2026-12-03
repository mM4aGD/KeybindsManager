#include <Geode/Geode.hpp>
using namespace geode::prelude;

static void registerGameplayKeybind(const char* setting, GJActionID action) {
    listenForKeybindSettingPresses(
        setting,
        [action](Keybind const&, bool down, bool repeat, double timestamp) {
            if (repeat) {
                return;
            }

            if (auto ui = UILayer::get()) {
                ui->handleAction(static_cast<int>(action), down, timestamp);
            }
        }
    );
}

$execute {
    registerGameplayKeybind("p1-jump", GJActionID::Player1Jump);
    registerGameplayKeybind("p2-jump", GJActionID::Player2Jump);
    registerGameplayKeybind("checkpoint-add", GJActionID::PlaceCheckpoint);
    registerGameplayKeybind("checkpoint-remove", GJActionID::DeleteCheckpoint);
    registerGameplayKeybind("next-startpos", GJActionID::StartPosNext);
    registerGameplayKeybind("previous-startpos", GJActionID::StartPosPrev);
}
