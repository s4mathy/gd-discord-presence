// Barra de porcentaje (como la de volumen + campo de texto) y ajuste de auto deafen por nivel
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>
#include "deafen.hpp"

using namespace geode::prelude;

namespace deafen {

PercentControl* PercentControl::create(float width, int initial, int touchPriority, std::function<void(int)> onChange) {
    auto node = new PercentControl();
    if (node->init(width, initial, touchPriority, std::move(onChange))) {
        node->autorelease();
        return node;
    }
    delete node;
    return nullptr;
}

bool PercentControl::init(float width, int initial, int touchPriority, std::function<void(int)> onChange) {
    if (!CCNode::init()) return false;
    m_onChange = std::move(onChange);
    m_percent = std::clamp(initial, 1, 99);

    float const sliderWidth = width - 95.f;
    m_slider = Slider::create(this, menu_selector(PercentControl::onSlider), 1.f);
    m_slider->setScale(sliderWidth / m_slider->m_groove->getContentSize().width);
    m_slider->setPosition({-width / 2 + sliderWidth / 2 + 5.f, 0.f});
    // Sin esto la ventana se come los toques y la barra no se mueve
    m_slider->m_touchLogic->setTouchPriority(touchPriority);
    this->addChild(m_slider);

    m_input = TextInput::create(55.f, "50", "bigFont.fnt");
    m_input->setFilter("0123456789");
    m_input->setMaxCharCount(2);
    m_input->setScale(.8f);
    m_input->setPosition({width / 2 - 45.f, 0.f});
    m_input->setCallback([this](std::string const& text) {
        if (text.empty()) return;
        this->apply(std::stoi(text), true, false);
    });
    this->addChild(m_input);

    auto sign = CCLabelBMFont::create("%", "bigFont.fnt");
    sign->setScale(.55f);
    sign->setPosition({width / 2 - 8.f, 0.f});
    this->addChild(sign);

    this->setPercent(m_percent);
    return true;
}

// Aplica el valor; los dos controles se mantienen iguales sin reescribir el texto mientras se teclea
void PercentControl::apply(int value, bool fromText, bool fromSlider) {
    value = std::clamp(value, 1, 99);
    if (!fromSlider) {
        m_slider->setValue((value - 1) / 98.f);
        m_slider->updateBar();
    }
    if (!fromText) m_input->setString(std::to_string(value), false);
    if (value == m_percent) return;
    m_percent = value;
    if (m_onChange) m_onChange(value);
}

void PercentControl::onSlider(CCObject* sender) {
    float v = static_cast<SliderThumb*>(sender)->getValue();
    this->apply(static_cast<int>(std::lround(1.f + v * 98.f)), false, true);
}

// Cambio desde fuera: no avisa al callback
void PercentControl::setPercent(int value) {
    m_percent = std::clamp(value, 1, 99);
    m_slider->setValue((m_percent - 1) / 98.f);
    m_slider->updateBar();
    m_input->setString(std::to_string(m_percent), false);
}

}

namespace {
class LevelPopup : public Popup {
    Ref<GJGameLevel> m_level;
    CCMenuItemToggler* m_toggle = nullptr;
    deafen::PercentControl* m_control = nullptr;
    CCLabelBMFont* m_status = nullptr;
    CCMenuItemSpriteExtra* m_reset = nullptr;
    bool m_on = false;
    int m_percent = 50;

    CCLabelBMFont* text(std::string const& value, char const* font, float scale, float x, float y, bool left = false) {
        auto label = CCLabelBMFont::create(value.c_str(), font);
        if (left) label->setAnchorPoint({0.f, .5f});
        label->limitLabelWidth(left ? 250.f : 310.f, scale, .1f);
        label->setPosition({x, y});
        m_mainLayer->addChild(label);
        return label;
    }

    void save() {
        deafen::setOwn(m_level, m_on, m_percent);
        this->updateStatus();
    }

    void updateStatus() {
        bool own = deafen::hasOwn(m_level);
        m_status->setString(own ? "Este nivel usa su propio ajuste" : "Este nivel usa el ajuste general");
        m_status->limitLabelWidth(310.f, .6f, .1f);
        m_reset->setVisible(own);
        m_reset->setEnabled(own);
    }

    void onToggle(CCObject* sender) {
        m_on = !static_cast<CCMenuItemToggler*>(sender)->isToggled();
        this->save();
    }

    void onReset(CCObject*) {
        deafen::clearOwn(m_level);
        auto config = deafen::forLevel(m_level);
        m_on = config.enabled;
        m_percent = config.percent;
        m_toggle->toggle(m_on);
        m_control->setPercent(m_percent);
        this->updateStatus();
    }

    bool init(GJGameLevel* level) {
        if (!Popup::init(340.f, 230.f)) return false;
        m_level = level;
        this->setTitle("Auto deafen del nivel");
        auto config = deafen::forLevel(level);
        m_on = config.enabled;
        m_percent = config.percent;

        this->text(std::string(level->m_levelName), "chatFont.fnt", .8f, 170.f, 182.f);

        m_toggle = CCMenuItemToggler::createWithStandardSprites(this, menu_selector(LevelPopup::onToggle), .7f);
        m_toggle->toggle(m_on);
        m_toggle->setPosition({40.f, 148.f});
        m_buttonMenu->addChild(m_toggle);
        this->text("Auto deafen en este nivel", "bigFont.fnt", .45f, 70.f, 148.f, true);

        m_control = deafen::PercentControl::create(300.f, m_percent, m_buttonMenu->getTouchPriority(), [this](int value) {
            m_percent = value;
            this->save();
        });
        m_control->setPosition({170.f, 100.f});
        m_mainLayer->addChild(m_control);

        m_status = this->text("", "chatFont.fnt", .6f, 170.f, 62.f);
        m_reset = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Usar el general", "goldFont.fnt", "GJ_button_04.png", .8f), this, menu_selector(LevelPopup::onReset));
        m_reset->setScale(.7f);
        m_reset->setPosition({170.f, 30.f});
        m_buttonMenu->addChild(m_reset);
        this->updateStatus();
        return true;
    }

public:
    static LevelPopup* create(GJGameLevel* level) {
        auto popup = new LevelPopup();
        if (popup->init(level)) {
            popup->autorelease();
            return popup;
        }
        delete popup;
        return nullptr;
    }
};
}

void deafen::openLevelPopup() {
    auto play = PlayLayer::get();
    if (!play || !play->m_level) return;
    LevelPopup::create(play->m_level)->show();
}
