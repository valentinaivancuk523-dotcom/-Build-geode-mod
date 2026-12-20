#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

namespace {
    bool g_safeMode = true;
    bool g_noclip = false;
    bool g_autoBot = false;
    bool g_autoComplete = false;
    int g_speedIndex = 0;

    float g_botTimer = 0.f;
    bool g_botHolding = false;

        constexpr float kSpeeds[] = { 1.0f, 0.5f, 1.5f, 2.0f };


}
