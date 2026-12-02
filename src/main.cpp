#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <functional>
#include <set>
#include <string>
#include <vector>

using namespace geode::prelude;

struct Theme {
	const char* name;
	float pad;
	float thick;
	float rot;
	bool corners;
};

static const std::vector<Theme> THEMES = {
	{"doodle", 4, 0.12f, 3.f, false},   {"3d", 6, 0.20f, 0.f, true},
	{"2.2", 3, 0.15f, 0.f, false},      {"1.9", 2, 0.10f, 0.f, false},
	{"2.1", 2, 0.12f, 0.f, false},      {"light", 3, 0.10f, 0.f, false},
	{"dark", 3, 0.14f, 0.f, true},      {"cartoon", 5, 0.22f, 4.f, false},
	{"teater", 8, 0.30f, 0.f, true},    {"old", 4, 0.18f, 2.f, false},
	{"simple", 2, 0.08f, 0.f, false},   {"modern", 3, 0.10f, 0.f, true},
	{"lava", 4, 0.20f, 0.f, true},      {"lava ice", 4, 0.20f, 0.f, true},
	{"ice", 5, 0.12f, 0.f, true},       {"forest", 6, 0.16f, 3.f, false},
	{"neon blue", 4, 0.10f, 0.f, true}, {"neon pink", 4, 0.10f, 0.f, true},
	{"neon black", 4, 0.10f, 0.f, true},{"neon white", 4, 0.10f, 0.f, true},
	{"neon red", 4, 0.10f, 0.f, true},  {"neon green", 4, 0.10f, 0.f, true},
	{"neon brown", 4, 0.10f, 0.f, true},{"japanese", 6, 0.14f, 0.f, true},
	{"chinese", 6, 0.18f, 0.f, true},   {"cardboard", 3, 0.20f, 1.f, false},
	{"prehistoric", 5, 0.24f, 5.f, false},{"sea", 5, 0.14f, 2.f, false},
	{"ocean", 6, 0.18f, 0.f, true},
};

static const std::vector<std::pair<std::string, std::vector<std::string>>> CATEGORIES = {
	{"simple",  {"simple", "light", "dark"}},
	{"modern",  {"modern", "3d", "2.2", "2.1", "1.9"}},
	{"culture", {"japanese", "chinese", "teater"}},
	{"neon",    {"neon blue", "neon pink", "neon black", "neon white",
	             "neon red", "neon green", "neon brown"}},
	{"basic",   {"light", "dark", "cardboard", "doodle"}},
	{"cartoon", {"cartoon", "doodle"}},
	{"ancient", {"old", "prehistoric", "cardboard"}},
	{"nature",  {"forest", "lava", "lava ice", "ice", "sea", "ocean"}},
};

enum class Target { Portal, Orb, Block, All3 };
enum class Kind { Portal, Orb, Block };

static int themeIndex(std::string const& n) {
	for (size_t i = 0; i < THEMES.size(); i++)
		if (n == THEMES[i].name) return (int)i;
	return 0;
}

static Kind kindOf(int id) {
	static const std::set<int> portals = {10, 11, 12, 13, 47, 99, 101, 111, 200, 201,
		202, 203, 286, 287, 660, 745, 747, 749, 1329, 1331, 1334};
	static const std::set<int> orbs = {36, 84, 141, 1022, 1330, 1333, 1704, 1751};
	if (portals.count(id)) return Kind::Portal;
	if (orbs.count(id)) return Kind::Orb;
	return Kind::Block;
}

static void piece(LevelEditorLayer* lel, CCPoint pos, float sx, float sy, float rot, int channel) {
	auto o = lel->createObject(1, pos, false);
	if (!o) return;
	o->updateCustomScaleX(sx);
	o->updateCustomScaleY(sy);
	o->setRotation(rot);
	if (o->m_baseColor) o->m_baseColor->m_colorID = channel;
	o->m_zLayer = ZLayer::B2;
}

static void decoBlock(LevelEditorLayer* lel, CCPoint c, Theme const& t, int ch) {
	float half = 15.f + t.pad;
	float len = (half * 2.f) / 30.f;
	piece(lel, c + CCPoint{0, half}, len, t.thick, t.rot, ch);
	piece(lel, c + CCPoint{0, -half}, len, t.thick, -t.rot, ch);
	piece(lel, c + CCPoint{half, 0}, t.thick, len, t.rot, ch);
	piece(lel, c + CCPoint{-half, 0}, t.thick, len, -t.rot, ch);
	if (t.corners)
		for (int sx : {-1, 1}) for (int sy : {-1, 1})
			piece(lel, c + CCPoint{sx * half, sy * half}, 0.25f, 0.25f, 45.f, ch);
}

static void decoOrb(LevelEditorLayer* lel, CCPoint c, Theme const& t, int ch) {
	float r = 18.f + t.pad;
	for (int sx : {-1, 1}) for (int sy : {-1, 1})
		piece(lel, c + CCPoint{sx * r, sy * r}, 0.2f + t.thick, 0.2f + t.thick, 45.f + t.rot, ch);
	if (t.corners) {
		piece(lel, c + CCPoint{0, r + 6}, t.thick, 0.4f, 0.f, ch);
		piece(lel, c + CCPoint{0, -(r + 6)}, t.thick, 0.4f, 0.f, ch);
	}
}

static void decoPortal(LevelEditorLayer* lel, CCPoint c, Theme const& t, int ch) {
	float h = 52.f + t.pad;
	piece(lel, c + CCPoint{0, h}, 1.2f, t.thick, t.rot, ch);
	piece(lel, c + CCPoint{0, -h}, 1.2f, t.thick, -t.rot, ch);
	for (int sx : {-1, 1})
		piece(lel, c + CCPoint{sx * 20.f, 0}, t.thick, (h * 2.f) / 30.f, 0.f, ch);
	if (t.corners)
		for (int sy : {-1, 1})
			piece(lel, c + CCPoint{0, sy * (h + 6)}, 0.3f, 0.3f, 45.f, ch);
}

static int applyDeco(Target target, std::string const& themeName) {
	auto ui = EditorUI::get();
	if (!ui) return 0;
	auto lel = ui->m_editorLayer;
	auto const& theme = THEMES[themeIndex(themeName)];
	int ch = 101 + themeIndex(themeName);

	std::vector<GameObject*> sel;
	for (auto o : CCArrayExt<GameObject*>(ui->getSelectedObjects())) sel.push_back(o);

	int count = 0;
	for (auto o : sel) {
		Kind k = kindOf(o->m_objectID);
		bool ok = target == Target::All3
			|| (target == Target::Portal && k == Kind::Portal)
			|| (target == Target::Orb && k == Kind::Orb)
			|| (target == Target::Block && k == Kind::Block);
		if (!ok) continue;
		auto pos = o->getPosition();
		switch (k) {
			case Kind::Portal: decoPortal(lel, pos, theme, ch); break;
			case Kind::Orb: decoOrb(lel, pos, theme, ch); break;
			case Kind::Block: decoBlock(lel, pos, theme, ch); break;
		}
		count++;
	}
	return count;
}

// Popup buatan sendiri (tidak memakai geode::Popup supaya aman di v6)
class DecoPopup : public CCLayerColor {
protected:
	int m_step = 0;
	Target m_target = Target::Block;
	std::string m_cat, m_theme;
	CCMenu* m_menu = nullptr;
	CCLabelBMFont* m_info = nullptr;
	CCSize m_boxSize = CCSize{340.f, 230.f};

	bool init() {
		if (!CCLayerColor::initWithColor(ccColor4B{0, 0, 0, 120})) return false;

		this->setTouchMode(kCCTouchesOneByOne);
		this->setTouchPriority(-500);
		this->setTouchEnabled(true);

		auto win = CCDirector::get()->getWinSize();
		CCPoint center = CCPoint{win.width / 2, win.height / 2};

		auto bg = CCScale9Sprite::create("GJ_square01.png");
		bg->setContentSize(m_boxSize);
		bg->setPosition(center);
		this->addChild(bg);

		auto title = CCLabelBMFont::create("Auto Deco", "goldFont.fnt");
		title->setPosition(center + CCPoint{0.f, m_boxSize.height / 2 - 22.f});
		this->addChild(title);

		m_info = CCLabelBMFont::create("", "bigFont.fnt");
		m_info->setScale(0.45f);
		m_info->setPosition(center + CCPoint{0.f, 68.f});
		this->addChild(m_info);

		m_menu = CCMenu::create();
		m_menu->setPosition(center);
		this->addChild(m_menu);

		this->render();
		return true;
	}

	bool ccTouchBegan(CCTouch*, CCEvent*) override { return true; }

	void close() {
		this->retain();
		this->removeFromParent();
		this->autorelease();
	}

	void addBtn(std::string const& text, CCPoint pos, std::function<void()> cb, float scale = 0.55f) {
		auto spr = ButtonSprite::create(text.c_str());
		spr->setScale(scale);
		auto btn = CCMenuItemExt::createSpriteExtra(spr, [cb](CCMenuItemSpriteExtra*) { cb(); });
		btn->setPosition(pos);
		m_menu->addChild(btn);
	}

	void grid(std::vector<std::pair<std::string, std::function<void()>>> const& items) {
		int cols = 3;
		for (size_t i = 0; i < items.size(); i++) {
			int r = i / cols, c = i % cols;
			addBtn(items[i].first, CCPoint{(c - 1) * 100.f, 35.f - r * 38.f}, items[i].second);
		}
	}

	void render() {
		m_menu->removeAllChildrenWithCleanup(true);
		std::vector<std::pair<std::string, std::function<void()>>> items;

		if (m_step == 0) {
			m_info->setString("Pilih target");
			items = {
				{"Portal", [this] { m_target = Target::Portal; m_step = 1; render(); }},
				{"Orb",    [this] { m_target = Target::Orb;    m_step = 1; render(); }},
				{"Block",  [this] { m_target = Target::Block;  m_step = 1; render(); }},
				{"Pick all 3", [this] { m_target = Target::All3; m_step = 1; render(); }},
			};
		} else if (m_step == 1) {
			m_info->setString("Pilih kategori");
			for (auto& cat : CATEGORIES) {
				std::string name = cat.first;
				items.push_back({name, [this, name] { m_cat = name; m_step = 2; render(); }});
			}
		} else if (m_step == 2) {
			m_info->setString(("Tema: " + m_cat).c_str());
			for (auto& cat : CATEGORIES) {
				if (cat.first != m_cat) continue;
				for (auto& th : cat.second)
					items.push_back({th, [this, th] { m_theme = th; m_step = 3; render(); }});
			}
		} else {
			m_info->setString((m_cat + " / " + m_theme).c_str());
			addBtn("Apply", CCPoint{0.f, 20.f}, [this] {
				int n = applyDeco(m_target, m_theme);
				FLAlertLayer::create("Auto Deco",
					n ? fmt::format("{} objek di-deco. Atur warna channel {} di menu Color.", n, 101 + themeIndex(m_theme))
					  : std::string("Tidak ada objek yang cocok. Pilih blocknya dulu!"),
					"OK")->show();
				this->close();
			}, 0.8f);
		}
		grid(items);

		if (m_step > 0)
			addBtn("Back", CCPoint{-60.f, -85.f}, [this] { m_step--; render(); }, 0.5f);
		addBtn("Tutup", CCPoint{m_step > 0 ? 60.f : 0.f, -85.f}, [this] { this->close(); }, 0.5f);
	}

public:
	static DecoPopup* create() {
		auto ret = new DecoPopup();
		if (ret->init()) {
			ret->autorelease();
			return ret;
		}
		delete ret;
		return nullptr;
	}

	void show() {
		auto scene = CCDirector::get()->getRunningScene();
		if (scene) scene->addChild(this, 10000);
	}
};

class $modify(DecoEditorUI, EditorUI) {
	bool init(LevelEditorLayer* lel) {
		if (!EditorUI::init(lel)) return false;

		auto winSize = CCDirector::get()->getWinSize();
		auto menu = CCMenu::create();
		menu->setID("auto-deco-menu"_spr);
		menu->setPosition({winSize.width - 45.f, winSize.height - 120.f});

		auto btn = CCMenuItemExt::createSpriteExtra(
			ButtonSprite::create("Deco"),
			[](CCMenuItemSpriteExtra*) {
				if (auto p = DecoPopup::create()) p->show();
			}
		);
		menu->addChild(btn);
		this->addChild(menu, 100);
		return true;
	}
};
