#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

// Turns down ONLY the menu track. It never touches the game's shared music
// volume, so level music keeps your normal volume from the game's options.
static void applyMenuVolume() {
	auto engine = FMODAudioEngine::sharedEngine();
	if (!engine) return;

	float vol = static_cast<float>(Mod::get()->getSettingValue<double>("volume"));

	for (auto const& entry : engine->m_fmodMusic) {
		int id = entry.first;

		// Only touch the menu loop, never level music.
		std::string path = engine->getActiveMusic(id);
		if (path.find("menuLoop") == std::string::npos) continue;

		if (auto channel = engine->getActiveMusicChannel(id)) {
			channel->setVolume(vol);
		}
	}
}

class $modify(MenuVolumeLayer, MenuLayer) {
	bool init() {
		if (!MenuLayer::init()) return false;

		applyMenuVolume();

		// Keep applying it every frame while the main menu is open, in case
		// the game starts, fades, or resets the music after init.
		this->schedule(schedule_selector(MenuVolumeLayer::tick), 0.0f);
		return true;
	}

	void tick(float) {
		applyMenuVolume();
	}
};

$execute {
	// Update the music live while the slider is being moved in settings.
	listenForSettingChanges<double>("volume", [](double) {
		applyMenuVolume();
	});
}
