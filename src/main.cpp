#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

// True while the menu volume override is in effect.
static bool s_active = false;

static void applyMenuVolume() {
	if (!s_active) return;
	auto engine = FMODAudioEngine::sharedEngine();
	if (!engine) return;

	float vol = static_cast<float>(Mod::get()->getSettingValue<double>("volume"));
	engine->setBackgroundMusicVolume(vol);
}

// Puts the music back to the volume set in the game's own options.
static void restoreNormalVolume() {
	if (!s_active) return;
	s_active = false;

	auto engine = FMODAudioEngine::sharedEngine();
	if (!engine) return;

	engine->setBackgroundMusicVolume(GameManager::sharedState()->m_bgVolume);
}

class $modify(MenuVolumeLayer, MenuLayer) {
	bool init() {
		if (!MenuLayer::init()) return false;

		s_active = true;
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

class $modify(MenuVolumePlayLayer, PlayLayer) {
	bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
		// Restore normal music volume before the level music starts.
		restoreNormalVolume();
		return PlayLayer::init(level, useReplay, dontCreateObjects);
	}
};

$execute {
	// Update the music live while the slider is being moved in settings.
	listenForSettingChanges<double>("volume", [](double) {
		applyMenuVolume();
	});
}
