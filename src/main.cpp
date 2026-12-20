#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/utils/async.hpp>
#include "ListManager.h"

using namespace geode::prelude;

class $modify(MenuLayer) {
    struct Fields {
        async::TaskHolder<web::WebResponse> m_request;
    };

    bool init() {
        if (!MenuLayer::init()) return false;
        if (ListManager::firstTimeOpen) return true;

        auto request = web::WebRequest();
        m_fields->m_request.spawn(
            "Grandpa Demon AREDL list",
            request.get("https://api.aredl.net/api/aredl/list"),
            [](web::WebResponse response) {
                if (!response.ok()) {
                    ListManager::firstTimeOpen = true;
                    ListManager::filterType = -2;
                    FLAlertLayer::create(
                        "Grandpa Demon",
                        "Could not load data from AREDL (HTTP " +
                            std::to_string(response.code()) +
                            "). Please restart the game and try again.",
                        "OK"
                    )->show();
                    return;
                }

                auto bodyResult = response.string();
                if (!bodyResult.isOk() || bodyResult.unwrap().empty() ||
                    bodyResult.unwrap() == "-1") {
                    ListManager::firstTimeOpen = true;
                    ListManager::filterType = -2;
                    FLAlertLayer::create(
                        "Grandpa Demon",
                        "ARED L returned an empty or invalid response. Please restart the game and try again.",
                        "OK"
                    )->show();
                    return;
                }

                ListManager::parseRequestString(bodyResult.unwrap());
                ListManager::firstTimeOpen = true;
                ListManager::filterType = -1;
            }
        );

        return true;
    }
};
