#pragma once
#include <Geode/Geode.hpp>

struct SimulationToggledEvent : geode::Event<SimulationToggledEvent, void()> {
    using Event::Event;
};

struct SimulationColorSettingsChangedEvent : geode::Event<SimulationColorSettingsChangedEvent, void()> {
    using Event::Event;
};

struct PaletteChangedEvent : geode::Event<PaletteChangedEvent, void()> {
    using Event::Event;
};

struct GradientToggledEvent : geode::Event<GradientToggledEvent, void()> {
    using Event::Event;
};
