#include <Geode/Geode.hpp>
using namespace geode::prelude;
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>

//ui

class keyBinPopup : public geode::Popup {
    private:
    bool init() {
        if (!Popup::init(380.f, 240.f))
            return false;

        auto winSize = m_mainLayer->getContentSize();

        auto keyBinBG = CCLayerColor::create(
            {40, 40, 66, 255},
            winSize.width,
            winSize.height
        );

        keyBinBG->setPosition({0.f, 0.f});

        m_mainLayer->addChild(keyBinBG);

        return true;
    }

    public:
    static keyBinPopup* create() {
        auto ret = new keyBinPopup();

        if (ret->init()) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};

class keyBinPopHan : public CCNode {
public:
    static keyBinPopHan* create() {
        auto ret = new keyBinPopHan();
        ret->autorelease();
        return ret;
    }

    void onClick(CCObject* sender) {
        keyBinPopup::create()->show();
    }
};

$on_mod(Loaded) {
    geode::ModPopupUIEvent().listen(
        [](FLAlertLayer* popup, std::string_view modID, std::optional<geode::Mod*> mod) {

            if (modID != "conia.keybinds-manager") {
                return ListenerResult::Propagate;
            }

            auto settingsButton = popup->getChildByID("settings-button");

            if (settingsButton) {
                auto handler = keyBinPopHan::create();
                popup->addChild(handler);

                auto settingsMenuItem = static_cast<CCMenuItem*>(settingsButton);
                settingsMenuItem->setEnabled(true);
                settingsMenuItem->setTarget(
                    handler,
                    menu_selector(keyBinPopHan::onClick)
                );
            }

            return ListenerResult::Propagate;
        }
    ).leak();
}
