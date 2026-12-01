#pragma once
// MetaModule-only widget substitutes for Stellar.
//
// Only included when building with -DMETAMODULE (see CMakeLists.txt in this
// folder). The VCV Rack build never sees this file.
//
// MetaModule draws Param/Jack/Light widgets itself (no NanoVG), so Stellar's
// hand-drawn widgets can't render there. Each class below keeps the SAME NAME
// and the SAME public fields the construction code in Stellar.cpp already sets,
// but uses the pattern proven on hardware by skyline-mm and the Spaces Command
// and Intel ports: bundled-SVG jacks, plain VCVButton with a separate light
// child, and bundled-SVG knob.
//
// Known visual differences on device (cosmetic only, the DSP is identical):
//  - Oscillator-select buttons are round buttons with a light (yellow for
//    Voice 1, red for Voice 2) instead of the square buttons that fill brass /
//    maroon when lit.
//  - Knobs are bundled SvgKnob art at the original 5.6 mm size (dark body, light pointer).
#include "plugin.hpp"

using namespace rack::componentlibrary;

struct StellarKnob : app::SvgKnob {
	StellarKnob() {
		minAngle = -0.8f * (float) M_PI;
		maxAngle = 0.8f * (float) M_PI;
		setSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/StellarKnob.svg")));
	}
};

struct StellarPort : app::SvgPort {
	StellarPort() {
		setSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/StellarJack.svg")));
	}
};
#define PJ301MPort StellarPort

struct StellarButton : VCVButton {
	Module* mod = nullptr;
	int lightId = -1;
	NVGcolor litColor{};    // ignored on MetaModule (light colour is chosen per voice)
	NVGcolor unlitColor{};  // ignored on MetaModule
};

// Pulled into StellarWidget (see Stellar.cpp): hands the button to the stock
// addParam(), then adds its light as a separate child at the button centre.
// Voice 1 buttons get a yellow (brass) light, Voice 2 a red (maroon) one.
#define MM_WIDGET_ADDPARAM_OVERLOADS \
	using ModuleWidget::addParam; \
	void addParam(StellarButton* b) { \
		ModuleWidget::addParam(static_cast<app::SvgSwitch*>(b)); \
		if (b->lightId < 0) return; \
		Vec c = b->box.pos.plus(b->box.size.div(2.f)); \
		bool voice2 = b->lightId == Stellar::AN2_LIGHT || b->lightId == Stellar::FM2_LIGHT \
			|| b->lightId == Stellar::SS2_LIGHT || b->lightId == Stellar::PL2_LIGHT; \
		if (voice2) \
			addChild(createLightCentered<MediumSimpleLight<RedLight>>(c, b->mod, b->lightId)); \
		else \
			addChild(createLightCentered<MediumSimpleLight<YellowLight>>(c, b->mod, b->lightId)); \
	}
