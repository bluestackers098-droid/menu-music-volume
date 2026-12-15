#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <cmath>

using namespace geode::prelude;

// TODO: cleanup globals later
static bool in_menu_state = false;
static bool got_vol = false;
static float normal_vol = 1.0f;

class MenuVolumeTicker : public CCObject {
public:
	void tick(float dt) {
		auto snd = FMODAudioEngine::sharedEngine();
		auto dir = CCDirector::sharedDirector();
		auto gm_inst = GameManager::sharedState();
		if (!snd || !dir || !gm_inst) return;

		if (!got_vol) {
			normal_vol = gm_inst->m_bgVolume;
			got_vol = true;
		}

		auto scn = dir->getRunningScene();
		if (!scn) return;

		if (typeinfo_cast<CCTransitionScene*>(scn)) return;

		// check if we are actually playing or editing
		bool playing = PlayLayer::get() != nullptr ||
			LevelEditorLayer::get() != nullptr ||
			scn->getChildByType<PlayLayer>(0) != nullptr ||
			scn->getChildByType<LevelEditorLayer>(0) != nullptr;

		if (!playing) {
			if (!in_menu_state) {
				log::info("Menu screen: applying menu music volume");
			}
			in_menu_state = true;
			float v = (float)Mod::get()->getSettingValue<double>("volume");
			snd->setBackgroundMusicVolume(v);
		}
		else if (in_menu_state) {
			in_menu_state = false;
			log::info("Entered a level: restoring music volume to {}", normal_vol);
			snd->setBackgroundMusicVolume(normal_vol);
		}
		else {
			float cur = snd->m_musicVolume;
			// floating point diff check
			if (std::abs(cur - normal_vol) > 0.001f) {
				log::info("In-level music volume is now {}", cur);
				normal_vol = cur;
			}
		}
	}
};

class $modify(MenuVolumeLayer, MenuLayer) {
	bool init() {
		if (!MenuLayer::init()) return false;

		static bool init_done = false;
		if (!init_done) {
			init_done = true;
			auto tkr = new MenuVolumeTicker();
			CCScheduler::get()->scheduleSelector(
				schedule_selector(MenuVolumeTicker::tick), tkr, 0.0f, false
			);
		}
		return true;
	}
};
