#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>

using namespace geode::prelude;

// True while the menu volume is being applied.
static bool s_overriding = false;

// Runs every frame. Uses the menu volume while the main menu is on screen,
// and puts the game's normal music volume back as soon as it isn't.
class $modify(MenuVolumeScheduler, CCScheduler) {
	void update(float dt) {
		CCScheduler::update(dt);

		auto engine = FMODAudioEngine::sharedEngine();
		auto director = CCDirector::sharedDirector();
		if (!engine || !director) return;

		auto scene = director->getRunningScene();
		if (!scene) return;

		// In the middle of changing screens: leave the volume alone.
		if (typeinfo_cast<CCTransitionScene*>(scene)) return;

		bool onMenu = scene->getChildByType<MenuLayer>(0) != nullptr;

		if (onMenu) {
			if (!s_overriding) {
				log::info("Main menu opened: applying menu music volume");
			}
			s_overriding = true;
			float vol = static_cast<float>(Mod::get()->getSettingValue<double>("volume"));
			engine->setBackgroundMusicVolume(vol);
		}
		else if (s_overriding) {
			s_overriding = false;
			// The music volume from the game's own options.
			float normal = GameManager::sharedState()->m_bgVolume;
			log::info("Left main menu: restoring music volume to {}", normal);
			engine->setBackgroundMusicVolume(normal);
		}
	}
};
