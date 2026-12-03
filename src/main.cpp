#include <Geode/Geode.hpp>
#include <array>
#include <utility>

using namespace geode::prelude;

$execute {
    static constexpr std::array<std::pair<const char*, GJActionID>, 6> bindings {{
        { "p1-jump", GJActionID::Player1Jump },
        { "p2-jump", GJActionID::Player2Jump },
        { "checkpoint-add", GJActionID::PlaceCheckpoint },
        { "checkpoint-remove", GJActionID::DeleteCheckpoint },
        { "next-startpos", GJActionID::StartPosNext },
        { "previous-startpos", GJActionID::StartPosPrev },
    }};

    for (auto [setting, action] : bindings) {
        listenForKeybindSettingPresses(setting, [action](Keybind const&, bool down, bool repeat, double timestamp) {
            if (repeat) return;
            if (auto ui = UILayer::get()) {
                ui->handleAction(static_cast<int>(action), down, timestamp);
            }
        });
    }
}
