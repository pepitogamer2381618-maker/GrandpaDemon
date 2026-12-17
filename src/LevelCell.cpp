
#include <Geode/Bindings.hpp>
#include <Geode/modify/LevelCell.hpp>
#include "ListManager.h"
#include "EffectsManager.h"

using namespace geode::prelude;

class $modify(LevelCell) {

    void loadCustomLevelCell() {
        LevelCell::loadCustomLevelCell();

        if (ListManager::demonIDList.empty()) {
            return;
        }

        if (m_level->m_stars != 10) {
            return;
        }

        int aredlPos = ListManager::getPositionOfID(m_level->m_levelID);
        if (aredlPos == -1 || aredlPos > 499) {
            return;
        }

        CCSprite* originalIcon = nullptr;

        for (auto* newObj : CCArrayExt<CCNode*>(m_mainLayer->getChildren())) {
            if (newObj->getZOrder() == 2) {
                newObj->setID("grd-demon-icon-layer");

                for (auto* child : CCArrayExt<CCNode*>(newObj->getChildren())) {
                    if (auto* sprite = typeinfo_cast<CCSprite*>(child)) {
                        if (sprite->getZOrder() == 3) {
                            originalIcon = sprite;
                            break;
                        }
                    }
                }
            }

            if (originalIcon != nullptr) {
                break;
            }
        }

        if (originalIcon == nullptr) {
            return;
        }

        CCSprite* newIcon = ListManager::getSpriteFromPosition(aredlPos, false);
        if (newIcon == nullptr) {
            return;
        }

        auto layer = m_mainLayer->getChildByID("grd-demon-icon-layer");
        if (layer == nullptr) {
            return;
        }

        auto newPos = originalIcon->getPosition();

        newIcon->setPosition(newPos);
        newIcon->setZOrder(originalIcon->getZOrder() + 25);

        std::vector<CCSprite*> toRemove;

        for (auto* child : CCArrayExt<CCNode*>(originalIcon->getChildren())) {
            if (auto* sprite = typeinfo_cast<CCSprite*>(child)) {
                if (sprite->getTag() == 69420) {
                    toRemove.push_back(sprite);
                }
            }
        }

        for (auto* sprite : toRemove) {
            sprite->removeFromParentAndCleanup(true);
        }

        std::vector<CCSprite*> iconsToMove;

        for (auto* child : CCArrayExt<CCNode*>(originalIcon->getChildren())) {
            if (auto* sprite = typeinfo_cast<CCSprite*>(child)) {
                iconsToMove.push_back(sprite);
            }
        }

        for (auto* sprite : iconsToMove) {
            sprite->setTag(69420);
            layer->addChild(sprite);
            sprite->setPosition(newPos);
        }

        originalIcon->setVisible(false);

        layer->addChild(newIcon);

        if (aredlPos <= 24) {
            EffectsManager::addInfinitySymbol(newIcon->getPosition(), layer, aredlPos);
        }
    }
};
