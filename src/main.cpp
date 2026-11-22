#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

// Applies the slider value to the currently playing background music.
static void applyMenuVolume() {
	auto engine = FMODAudioEngine::sharedEngine();
	if (!engine) return;

	float vol = static_cast<float>(Mod::get()->getSettingValue<double>("volume"));
	engine->setBackgroundMusicVolume(vol);
}

class $modify(MenuVolumeLayer, MenuLayer) {
	bool init() {
		if (!MenuLayer::init()) return false;

		applyMenuVolume();

		// The game can start/fade the menu music slightly after init,
		// so apply the volume again shortly afterwards.
		this->scheduleOnce(schedule_selector(MenuVolumeLayer::reapplyVolume), 0.5f);
		return true;
	}

	void reapplyVolume(float) {
		applyMenuVolume();
	}
};

$execute {
	// Update the music live while the slider is being moved in settings.
	listenForSettingChanges<double>("volume", [](double) {
		applyMenuVolume();
	});
}
