#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

namespace {
    bool isLocked() {
        auto pl = PlayLayer::get();
        if (!pl || pl->m_isPracticeMode || pl->m_isTestMode) {
            return false;
        }

        int currentPercent = pl->getCurrentPercentInt();
        int minPercent = static_cast<int>(Mod::get()->getSettingValue<int64_t>("min-percent"));

        return currentPercent >= minPercent;
    }
}

class $modify(AntiMisclickPauseLayer, PauseLayer) {
    void onRestart(CCObject* sender) {
        if (isLocked()) return;
        PauseLayer::onRestart(sender);
    }

    void onRestartFull(CCObject* sender) {
        if (isLocked()) return;
        PauseLayer::onRestartFull(sender);
    }

    void onQuit(CCObject* sender) {
        if (isLocked()) return;
        PauseLayer::onQuit(sender);
    }
};
