#pragma once
// Magic Tiles 3 (13.112.101), solo/offline. Methods resolved by name through BNM.
#include <atomic>

namespace Mods {
    inline std::atomic<bool> noFail{false}, autoPlay{false}, speedOn{false};
    inline std::atomic<float> speed{1.0f};
    inline int hooked = 0;

    // x0-x3 and d0-d3 are both forwarded, so the exact parameter types do not matter
    using Fn = void (*)(void *, void *, void *, void *, double, double, double, double);
    inline Fn oLose, oWrong, oMissed;
#define BLOCKABLE(name, orig) \
    inline void name(void *a, void *b, void *c, void *d, double e, double f, double g, double h) { \
        if (!noFail) orig(a, b, c, d, e, f, g, h); }
    BLOCKABLE(hLose, oLose)
    BLOCKABLE(hWrong, oWrong)
    BLOCKABLE(hMissed, oMissed)

    inline bool (*oAuto)(void *, void *);
    inline bool hAuto(void *self, void *mi) { return autoPlay || oAuto(self, mi); }

    inline void (*oSpeed)(void *, float, void *);
    inline void hSpeed(void *self, float v, void *mi) { oSpeed(self, speedOn ? v * speed.load() : v, mi); }

    inline void Install() {
        BNM::LoadClass core("", "GamePlayCore");
        auto add = [&](const char *name, int args, void *repl, void **orig) {
            void *target = (void *) core.GetMethodByName(name, args).GetOffset();
            if (!target) { LOGE("GamePlayCore.%s not found", name); return; }
            hook(target, repl, orig);
            ++hooked;
        };
        add("Lose", 0, (void *) hLose, (void **) &oLose);
        add("LoseClickWrong", 2, (void *) hWrong, (void **) &oWrong);
        add("LoseTileGoOutOfScreen", 1, (void *) hMissed, (void **) &oMissed);
        add("get_IsAutoplay", 0, (void *) hAuto, (void **) &oAuto);
        add("SetSpeed", 1, (void *) hSpeed, (void **) &oSpeed);
    }

    inline void Draw() {
        ImGui::SetNextWindowSize(ImVec2(520, 0), ImGuiCond_FirstUseEver);
        ImGui::Begin("Magic Tiles - FirstGlory");
        bool a = noFail, b = autoPlay, c = speedOn;
        float v = speed;
        if (ImGui::Checkbox("Vie infinie", &a)) noFail = a;
        if (ImGui::Checkbox("Jeu auto", &b)) autoPlay = b;
        if (ImGui::Checkbox("Vitesse", &c)) speedOn = c;
        if (ImGui::SliderFloat("x", &v, 0.5f, 2.0f, "%.2f")) speed = v;
        ImGui::Text("Hooks : %d/5", hooked);
        ImGui::End();
    }
}
