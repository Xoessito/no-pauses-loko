#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJGameLevel.hpp>

using namespace geode::prelude;

// true = pausaste en esta run y ya no cuenta
static bool s_runAnulada = false;

class $modify(AnulaPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        s_runAnulada = false;
        return PlayLayer::init(level, useReplay, dontCreateObjects);
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        s_runAnulada = false; // nuevo intento, vuelve a contar
    }

    void pauseGame(bool unfocused) {
        // m_isTestMode = startpos; practica y startpos se ignoran
        bool anular = !s_runAnulada && !m_isPracticeMode && !m_isTestMode
            && !m_hasCompletedLevel && !m_player1->m_isDead;

        PlayLayer::pauseGame(unfocused);

        if (anular) {
            s_runAnulada = true;
            queueInMainThread([] {
                FLAlertLayer::create(
                    "ADVERTENCIA",
                    "Pausaste en una run desde 0%.\n<cr>Esta run ya no cuenta</c>: ni new best ni completado.",
                    "Ni modo"
                )->show();
            });
        }
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        bool antes = m_isTestMode;
        if (s_runAnulada) m_isTestMode = true;
        PlayLayer::destroyPlayer(player, object);
        m_isTestMode = antes;
    }

    void levelComplete() {
        bool antes = m_isTestMode;
        if (s_runAnulada) m_isTestMode = true;
        PlayLayer::levelComplete();
        m_isTestMode = antes;
    }

    void showNewBest(bool newReward, int orbs, int diamonds, bool demonKey, bool noRetry, bool noTitle) {
        if (s_runAnulada) return;
        PlayLayer::showNewBest(newReward, orbs, diamonds, demonKey, noRetry, noTitle);
    }

    void onQuit() {
        PlayLayer::onQuit();
        s_runAnulada = false;
    }
};

// Seguro extra: no guardar porcentaje de una run anulada
class $modify(GJGameLevel) {
    void savePercentage(int percent, bool isPracticeMode, int clicks, int attempts, bool isChkValid) {
        if (s_runAnulada) return;
        GJGameLevel::savePercentage(percent, isPracticeMode, clicks, attempts, isChkValid);
    }
};
