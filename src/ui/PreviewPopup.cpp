#include "PreviewPopup.hpp"

#include <cw.h>

#include <rhatt/prelude.h>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace cw::previews;

#define IS_NOT_MIN m_page > 1
#define IS_NOT_MAX m_page < m_size

bool PreviewPopup::init(uint8_t page, uint8_t size, std::string url) {
    m_page = page;
    m_size = size;
    m_url = std::move(url);

    if (!GeodePopup::init(380.0f, 250.0f)) return false;

    setTitle("Preview");

    m_prevBtn = Button::createWithSpriteFrameName(
        "GJ_arrow_02_001.png",
        [this](Button* sender) {
            stepPage(-1);
        }
    );
    m_prevBtn->setID("previous-btn");
    m_prevBtn->setVisible(IS_NOT_MIN);
    m_prevBtn->setZOrder(9);

    m_nextBtn = Button::createWithSpriteFrameName(
        "GJ_arrow_02_001.png",
        [this](Button* sender) {
            stepPage(1);
        }
    );
    m_nextBtn->setID("next-btn");
    m_nextBtn->setVisible(IS_NOT_MAX);
    m_nextBtn->setZOrder(9);

    static_cast<CCSprite*>(m_nextBtn->getDisplayNode())->setFlipX(true);

    m_mainLayer->addChildAtPosition(m_prevBtn, Anchor::Left, { -20.0f, 0.0f });
    m_mainLayer->addChildAtPosition(m_nextBtn, Anchor::Right, { 20.0f, 0.0f });

    m_imageCount = Label::create(fmt::format("Image {}/{}", m_page, m_size), "goldFont.fnt");
    m_imageCount->setScale(0.425f);
    m_imageCount->setAnchorPoint({ 0.5f, 0.0f });
    m_imageCount->setAlignment(Label::Alignment::Center);

    m_mainLayer->addChildAtPosition(m_imageCount, Anchor::Bottom, { 0.0f, 10.0f }, false);

    showImage(page);

    return true;
}

void PreviewPopup::showImage(uint8_t page) {
    if (m_currentImage) m_currentImage->removeFromParent();

    cw::WebSprite* spr;

    if (auto const it = m_sprites.find(page); it != m_sprites.end()) {
        spr = it->second;
        onLoad(spr);
    } else {
        spr = cw::WebSprite::create({ 335.0f, 190.0f });
        m_sprites[page] = spr;

        auto url = fmt::format("{}{}.png", m_url, page);

#ifdef CW_TESTING
        log::trace("Requesting preview at {}", url);
#endif

        spr->load(std::move(url), [this, spr](cw::WebSprite::LoadResult res) {
            if (res.isOk()) onLoad(spr);
        });
    };

    m_currentImage = spr;

    m_mainLayer->addChildAtPosition(spr, Anchor::Center, { 0.0f, -5.0f });
}

void PreviewPopup::onLoad(cw::WebSprite* spr) {
    auto maxWidth = 340.0f;
    auto maxHeight = 210.0f;

    auto imageSize = spr->getScaledContentSize() + CCSize{ 6.0f, 6.0f };
}

void PreviewPopup::stepPage(int8_t step) {
    if (m_page > 0) m_page += step;
    m_page = std::min(m_page, m_size);

    m_prevBtn->setVisible(IS_NOT_MIN);
    m_nextBtn->setVisible(IS_NOT_MAX);

    m_imageCount->setText(fmt::format("Image {}/{}", m_page, m_size));

    showImage(m_page);
}

PreviewPopup* PreviewPopup::create(uint8_t page, uint8_t size, std::string url) {
    auto ret = new PreviewPopup();
    if (ret->init(page, size, std::move(url))) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}