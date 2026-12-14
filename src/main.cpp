#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>

using namespace geode::prelude;

// True while the menu volume is being applied.
static bool s_overriding = false;

// Your normal (in-level) music volume. Kept up to date while you're in a level.
static bool s_haveNormal = false;
static float s_normal = 1.0f;

class $modify(MenuVolumeScheduler, CCScheduler) {
	void update(float dt) {
		CCScheduler::update(dt);

		auto engine = FMODAudioEngine::sharedEngine();
		auto director = CCDirector::sharedDirector();
		auto gm = GameManager::sharedState();
		if (!engine || !director || !gm) return;

		// Starting guess for the normal volume: the game's saved music setting.
		if (!s_haveNormal) {
			s_normal = gm->m_bgVolume;
			s_haveNormal = true;
		}

		auto scene = director->getRunningScene();
		if (!scene) return;

		// In the middle of changing screens: leave the volume alone.
		if (typeinfo_cast<CCTransitionScene*>(scene)) return;

		bool inLevel =
			PlayLayer::get() != nullptr ||
			LevelEditorLayer::get() != nullptr ||
			scene->getChildByType<PlayLayer>(0) != nullptr ||
			scene->getChildByType<LevelEditorLayer>(0) != nullptr;

		if (!inLevel) {
			if (!s_overriding) {
				log::info("Menu screen: applying menu music volume");
			}
			s_overriding = true;
			float vol = static_cast<float>(Mod::get()->getSettingValue<double>("volume"));
			engine->setBackgroundMusicVolume(vol);
		}
		else if (s_overriding) {
			// Just entered a level: put your normal volume back.
			s_overriding = false;
			log::info("Entered a level: restoring music volume to {}", s_normal);
			engine->setBackgroundMusicVolume(s_normal);
		}
		else {
			// In a level and not overriding: whatever the volume is now is your
			// normal volume (this picks up changes made in the pause menu).
			float current = engine->m_musicVolume;
			if (std::abs(current - s_normal) > 0.001f) {
				log::info("In-level music volume is now {}", current);
				s_normal = current;
			}
		}
	}
};
