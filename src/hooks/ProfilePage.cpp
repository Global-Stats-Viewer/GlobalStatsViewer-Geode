#include <gsv.hpp>

#include <Geode/Geode.hpp>

#include <Geode/modify/ProfilePage.hpp>

using namespace geode::prelude;
using namespace gsv::prelude;

class $modify(ProfilePage) {
    struct Fields {
        TaskHolder<srv::APIResult<srv::ProfileHeader>> m_task;
    };

    void loadPageFromUserInfo(GJUserScore* score) {
        ProfilePage::loadPageFromUserInfo(score);

        m_fields->m_task.spawn(
            srv::req::getProfileHeader(2),
            [this, score](srv::APIResult<srv::ProfileHeader> res) {
                if (res.isOk()) {
                    auto arrowBtnSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
                    auto trophy = CCSprite::createWithSpriteFrameName("logowhiteoutlineGrayHighContrast.png"_spr);

                    arrowBtnSpr->addChildAtPosition(trophy, Anchor::Center);

                    auto arrowBtn = Button::createWithNode(
                        arrowBtnSpr,
                        [score, user = std::move(res).unwrap()](auto) {
                            StatsOverviewPage::create(score, user)->show();
                        }
                    );
                    arrowBtn->setScale(0.875f);

                    addChildAtPosition(arrowBtn, Anchor::Right, { -(arrowBtn->getScaledContentWidth() * 0.625f), 0.0f }, false);
                };
            }
        );
    }
};