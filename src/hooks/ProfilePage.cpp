#include <gsv.hpp>

#include <web/API.hpp>

#include <ui/profile/StatsOverviewPage.hpp>

#include <Geode/modify/ProfilePage.hpp>
#include <Geode/binding/GJUserScore.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/ProcessPopup.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

class $modify(ProfilePage) {
    struct Fields {
        TaskHolder<APIResult<model::ProfileHeader>> m_task;
        std::optional<model::ProfileHeader> m_profile;

        Function<void(APIResult<model::ProfileHeader>)> m_callback = nullptr;
    };

    void loadPageFromUserInfo(GJUserScore* score) {
        ProfilePage::loadPageFromUserInfo(score);

        auto f = m_fields.self();

        auto const spawnTask = [f, score]() {
            if (!f->m_task.isPending()) f->m_task.spawn(
                API::get().getProfileHeader(model::ProfileID::gd(score->m_accountID)),
                [f, score](APIResult<model::ProfileHeader> res) {
                    if (res.isOk()) {
                        log::info("{}", res.unwrap().playerInfo.id);
                        if (f->m_callback) return f->m_callback(std::move(res));

                        f->m_profile = std::move(res).unwrap();
                    } else {
                        log::error("{}", res.unwrapErr().toString());
                        if (f->m_callback) f->m_callback(std::move(res));
                    };
                }
            );
        };

        auto arrowBtn = Button::createWithSpriteFrameName(
            "GSV_arrow.png"_spr,
            [f, score, spawnTask](auto) {
                if (f->m_profile.has_value()) return StatsOverviewPage::create(score, &f->m_profile.value())->show();
                spawnTask();

                auto progress = Ref(ProcessPopup::create("Loading profile..."));
                progress->show();

                f->m_callback = [f, progress, score](APIResult<model::ProfileHeader> res) {
                    if (res.isOk()) {
                        f->m_profile = std::move(res).unwrap();
                        StatsOverviewPage::create(score, &f->m_profile.value())->show();
                        progress->removeFromParent();
                    } else {
                        progress->setFailure("Failed to load profile");
                    };
                };

                progress->setCloseCallback([f](ProcessPopup* sender, ProcessPopup::State state) {
                    f->m_callback = nullptr;
                    sender->removeFromParent();
                });
            }
        );
        arrowBtn->setScale(0.925f);

        spawnTask();

        addChildAtPosition(arrowBtn, Anchor::Right, { -(arrowBtn->getScaledContentWidth() * 0.675f), 0.0f }, false);
    }
};