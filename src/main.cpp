#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/utils/web.hpp>
#include "ListManager.h"

using namespace geode::prelude;

class $modify(MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        if (ListManager::firstTimeOpen) return true;

        web::AsyncWebRequest()
            .fetch("https://api.aredl.net/api/aredl/list")
            .text()
            .then([](std::string const& str) {
                if (str.empty() || str == "-1") {
                    ListManager::firstTimeOpen = true;
                    ListManager::filterType = -2;
                    FLAlertLayer::create("Grandpa Demon",
                        "Could not load data from AREDL. Please restart the game and try again.",
                        "OK")->show();
                    return;
                }
                ListManager::parseRequestString(str);
                ListManager::firstTimeOpen = true;
                ListManager::filterType = -1;
            })
            .expect([](std::string const& error) {
                ListManager::firstTimeOpen = true;
                ListManager::filterType = -2;
                FLAlertLayer::create("Grandpa Demon",
                    "Could not load data from AREDL.\n" + error,
                    "OK")->show();
            });
        return true;
    }
};
