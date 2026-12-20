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
        request.userAgent("GrandpaDemon/1.0 (Geometry Dash Geode mod)");

        m_fields->m_request.spawn(
            "Grandpa Demon AREDL list",
            request.get("https://api.aredl.net/v2/api/aredl/levels"),
            [](web::WebResponse response) {
                if (!response.ok()) {
                    ListManager::firstTimeOpen = true;
                    ListManager::filterType = -2;
                    FLAlertLayer::create(
                        "Grandpa Demon",
                        "AREDL API v2 rejected the request (HTTP " +
                            std::to_string(response.code()) +
                            "). Please check your connection and restart the game.",
                        "OK"
                    )->show();
                    return;
                }

                auto bodyResult = response.string();
                if (!bodyResult.isOk()) {
                    ListManager::firstTimeOpen = true;
                    ListManager::filterType = -2;
                    FLAlertLayer::create(
                        "Grandpa Demon",
                        "Could not read the AREDL response. Please restart the game and try again.",
                        "OK"
                    )->show();
                    return;
                }

                auto body = bodyResult.unwrap();
                if (body.empty() || body == "-1" ||
                    !ListManager::parseRequestString(body) ||
                    ListManager::demonIDList.empty()) {
                    ListManager::firstTimeOpen = true;
                    ListManager::filterType = -2;
                    FLAlertLayer::create(
                        "Grandpa Demon",
                        "AREDL returned an empty or invalid level list. Please restart the game and try again.",
                        "OK"
                    )->show();
                    return;
                }

                ListManager::firstTimeOpen = true;
                ListManager::filterType = -1;
            }
        );

        return true;
    }
};
