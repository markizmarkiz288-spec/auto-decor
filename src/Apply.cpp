#include <Geode/Geode.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/EditorUI.hpp>
#include <Geode/binding/GameObject.hpp>
#include "Apply.hpp"

using namespace geode::prelude;

namespace {
    // Builds a GD object string ("key,value,key,value;") out of key/value pairs.
    struct ObjBuilder {
        std::string out;

        void add(std::initializer_list<std::pair<int, std::string>> kv) {
            bool first = true;
            for (auto const& [k, v] : kv) {
                if (!first) out += ',';
                out += fmt::format("{},{}", k, v);
                first = false;
            }
            out += ';';
        }
    };

    std::string S(int v) { return std::to_string(v); }
    std::string F(double v) { return fmt::format("{:.2f}", v); }

    constexpr int ID_COLOR = 899;
    constexpr int ID_MOVE = 901;
    constexpr int ID_PULSE = 1006;
    constexpr int ID_SPAWN = 1268;
    constexpr int ID_SHAKE = 1520;

    constexpr int CH_BG = 1000;
    constexpr int CH_GROUND = 1001;
    constexpr int CH_LINE = 1002;
    constexpr int CH_3DL = 1003;
    constexpr int CH_GROUND2 = 1009;

    constexpr int START_X = -30; // left of the player start so the triggers fire immediately
}

bool applyTheme(Theme const& t) {
    auto editor = LevelEditorLayer::get();
    if (!editor) return false;

    auto mod = Mod::get();
    double fade = mod->getSettingValue<double>("fade-in");
    std::string density = mod->getSettingValue<std::string>("pulse-density");
    bool shakeOn = mod->getSettingValue<bool>("shake");
    bool driftOn = mod->getSettingValue<bool>("drift");
    int driftGroup = static_cast<int>(mod->getSettingValue<int64_t>("drift-group"));
    int driftDist = static_cast<int>(mod->getSettingValue<int64_t>("drift-distance"));

    // helper groups for the loops, kept next to the drift group
    auto nearId = [&](int n) { return driftGroup > 4 ? driftGroup - n : driftGroup + n; };
    int swayA = nearId(1);   // move right + spawn loop
    int swayB = nearId(2);   // move left + spawn loop
    int pulseLoop = nearId(3);

    ObjBuilder b;
    int row = 0;
    auto y = [&]() { return S(15 + 30 * row++); };

    // --- colours ---
    auto color = [&](int channel, Rgb c) {
        b.add({{1, S(ID_COLOR)}, {2, S(START_X)}, {3, y()},
               {7, S(c.r)}, {8, S(c.g)}, {9, S(c.b)},
               {10, F(fade)}, {23, S(channel)}, {35, "1"}});
    };
    color(CH_BG, t.bg);
    color(CH_GROUND, t.ground);
    color(CH_GROUND2, t.ground);
    color(CH_LINE, t.accent);
    color(CH_3DL, t.accent);

    // --- shake ---
    if (t.shake && shakeOn) {
        b.add({{1, S(ID_SHAKE)}, {2, S(START_X)}, {3, y()},
               {10, "0.60"}, {75, "2"}, {76, "0.03"}});
    }

    // --- background pulse loop ---
    double interval = 0;
    if (density == "Low") interval = 4.0;
    else if (density == "Medium") interval = 2.0;
    else if (density == "High") interval = 1.0;

    if (interval > 0) {
        // pulse (spawn triggered, member of the pulse loop group)
        b.add({{1, S(ID_PULSE)}, {2, S(START_X)}, {3, y()},
               {7, S(t.accent.r)}, {8, S(t.accent.g)}, {9, S(t.accent.b)},
               {45, "0.20"}, {46, "0.00"}, {47, F(interval * 0.6)},
               {48, "0"}, {51, S(CH_BG)}, {52, "0"},
               {62, "1"}, {87, "1"}, {57, S(pulseLoop)}});
        // spawn trigger that re-calls the loop group after `interval` seconds
        b.add({{1, S(ID_SPAWN)}, {2, S(START_X)}, {3, y()},
               {51, S(pulseLoop)}, {63, F(interval)},
               {62, "1"}, {87, "1"}, {57, S(pulseLoop)}});
        // kick-off at level start
        b.add({{1, S(ID_SPAWN)}, {2, S(START_X)}, {3, y()},
               {51, S(pulseLoop)}, {63, "0"}});
    }

    // --- sway loop for the drift group ---
    if (driftOn) {
        // move right, then spawn the "left" group after 3s
        b.add({{1, S(ID_MOVE)}, {2, S(START_X)}, {3, y()},
               {28, S(driftDist)}, {29, "0"}, {10, "3.00"}, {30, "1"}, {85, "2.00"},
               {51, S(driftGroup)}, {62, "1"}, {87, "1"}, {57, S(swayA)}});
        b.add({{1, S(ID_SPAWN)}, {2, S(START_X)}, {3, y()},
               {51, S(swayB)}, {63, "3.00"},
               {62, "1"}, {87, "1"}, {57, S(swayA)}});
        // move left, then spawn the "right" group after 3s
        b.add({{1, S(ID_MOVE)}, {2, S(START_X)}, {3, y()},
               {28, S(-driftDist)}, {29, "0"}, {10, "3.00"}, {30, "1"}, {85, "2.00"},
               {51, S(driftGroup)}, {62, "1"}, {87, "1"}, {57, S(swayB)}});
        b.add({{1, S(ID_SPAWN)}, {2, S(START_X)}, {3, y()},
               {51, S(swayA)}, {63, "3.00"},
               {62, "1"}, {87, "1"}, {57, S(swayB)}});
        // kick-off at level start
        b.add({{1, S(ID_SPAWN)}, {2, S(START_X)}, {3, y()},
               {51, S(swayA)}, {63, "0"}});

        // put the selected objects into the drift group
        if (auto ui = EditorUI::get()) {
            if (auto sel = ui->getSelectedObjects()) {
                for (auto obj : CCArrayExt<GameObject*>(sel)) {
                    obj->addToGroup(driftGroup);
                }
            }
        }
    }

    // second arg false = record undo
    editor->createObjectsFromString(b.out, false, true);
    return true;
}
