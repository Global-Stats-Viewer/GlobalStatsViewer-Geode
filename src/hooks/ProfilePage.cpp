#include <gsv.hpp>

#include <web/API.hpp>

#include <ui/util.hpp>
#include <ui/profile/StatsOverviewPage.hpp>

#include <Geode/ui/Button.hpp>
#include <Geode/ui/ProcessPopup.hpp>

#include <Geode/binding/GJUserScore.hpp>

#include <Geode/modify/ProfilePage.hpp>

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

        auto winWide = isWindowWide();

        auto arrowBtn = Button::createWithNode(
            createArrowBtn(ListPlatform::GSV, winWide ? 0.0f : 90.0f),
            [f, score, winWide, spawnTask](auto) {
                if (f->m_profile.has_value()) return StatsOverviewPage::create(score, &f->m_profile.value())->show();
                spawnTask();

                auto progress = ProcessPopup::create("Loading profile...");
                progress->show();

                f->m_callback = [f, progress = Ref(progress), score](APIResult<model::ProfileHeader> res) {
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

        if (winWide) {
            addChildAtPosition(arrowBtn, Anchor::Right, { -(arrowBtn->getScaledContentWidth() * 0.675f), 0.0f }, false);
        } else {
            addChildAtPosition(arrowBtn, Anchor::Bottom, { 0.0f, arrowBtn->getScaledContentHeight() * 0.55f }, false);
        }
    }
};