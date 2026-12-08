// //geode header
// #include <Geode/Geode.hpp>

// #include <Geode/loader/Event.hpp>
// #include <Geode/utils/web.hpp>

// #include "GSVUtils.hpp"

// //geode namespace
// using namespace geode::prelude;

// std::vector<std::string> GSVUtils::substring(std::string s, std::string d) {
//     std::vector<std::string> res;
//     std::string delim = std::move(d);
//     std::string token;

//     for (int i = 0; i < s.size(); i++) {
//         bool flag = true;
//         for (int j = 0; j < delim.size(); j++) {
//             if (s[i + j] != delim[j]) flag = false;
//         }
//         if (flag) {
//             if (token.size() > 0) {
//                 res.push_back(token);
//                 token = "";
//                 i += delim.size() - 1;
//             }
//         } else {
//             token += s[i];
//         }
//     }
//     res.push_back(token);
//     return res;
// }

// std::string GSVUtils::trimUnicode(std::string input, bool strict) {
//     std::string result;
//     std::string allowedChars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890!@#$%^&*()-_=+[]{}\\|'\";:.>,</?`~ ";
//     if (strict) allowedChars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890 ";

//     bool lastWasSpace = false;

//     for (auto c : input) {
//         for (auto ch : allowedChars) {
//             if (c == ch) {
//                 if (c == ' ') {
//                     if (!lastWasSpace) result.push_back(c);
//                     lastWasSpace = (c == ' ');
//                 } else {
//                     result.push_back(c);
//                     lastWasSpace = false;
//                 }
//                 break;
//             }
//         }
//     }

//     // get those trailing spaces outta there
//     for (auto c : result) {
//         if (result.back() == ' ') {
//             result.pop_back();
//         } else if (result.front() == ' ') {
//             result.erase(result.begin());
//         } else {
//             break;
//         }
//     }

//     return result;
// }

// std::string GSVUtils::formatNumber(double input, GSVStatDisplayType type) {
//     if (input < 1000.0f) return std::to_string(static_cast<int>(floor(input)));

//     switch (type) {
//         case GSVStatDisplayType::Commas: {
//             std::string numStr = std::to_string(static_cast<long long>(input));
//             int insertPosition = numStr.length() - 3;
//             while (insertPosition > 0) {
//                 numStr.insert(insertPosition, ",");
//                 insertPosition -= 3;
//             }
//             return numStr;
//         }
//         case GSVStatDisplayType::Truncated: {
//             const char* suffixes[] = { "", "k", "M", "B", "T" };
//             int suffixIndex = 0;
//             while (input >= 1000.0 && suffixIndex < 4) {
//                 input /= 1000.0;
//                 suffixIndex++;
//             }
//             char buffer[50];
//             std::snprintf(buffer, sizeof(buffer), "%.1f%s", input, suffixes[suffixIndex]);
//             return std::string(buffer);
//         }
//         case GSVStatDisplayType::Scientific: {
//             char buffer[50];
//             std::snprintf(buffer, sizeof(buffer), "%.2e", input);
//             return std::string(buffer);
//         }
//         default:
//             return std::to_string(input);
//     }
// }

// void GSVUtils::scaleToContentSize(cocos2d::CCNode* node, float width, float height, float minScale) {
//     if (!node) return;
//     auto contentSize = node->getContentSize();
//     float scaleX = width / contentSize.width;
//     float scaleY = height / contentSize.height;
//     float scale = std::min(scaleX, scaleY);
//     if (minScale > 0.f && scale < minScale) scale = minScale;
//     node->setScale(scale);

//     return;
// }

// void GSVUtils::scaleToContentWidth(cocos2d::CCNode* node, float width, float minScale) {
//     auto contentSize = node->getContentSize();
//     float scaleX = width / contentSize.width;
//     if (minScale > 0.f && scaleX < minScale) scaleX = minScale;
//     node->setScale(scaleX);
// }

// void GSVUtils::scaleToContentHeight(cocos2d::CCNode* node, float height, float minScale) {
//     auto contentSize = node->getContentSize();
//     float scaleY = height / contentSize.height;
//     if (minScale > 0.f && scaleY < minScale) scaleY = minScale;
//     node->setScale(scaleY);

//     return;
// }

// std::vector<GSVCompletionData> GSVUtils::getCompletionData() {
//     auto res = std::vector<GSVCompletionData>();

//     // check completed levels in player's save file
//     auto gsm = GameStatsManager::sharedState();
//     auto glm = GameLevelManager::sharedState();

//     for (auto obj : glm->getCompletedLevels(true)->asExt()) {
//         GJGameLevel* level = static_cast<GJGameLevel*>(obj);

//         if (!gsm->hasCompletedOnlineLevel(level->m_levelID.value()) || level->m_stars.value() == 0) continue;

//         auto levelID = level->m_levelID.value();
//         auto attempts = level->m_attempts.value();
//         auto completionTime = (level->isPlatformer()) ? level->m_bestTime : 0;
//         auto worstFail = 0;

//         // calculate worst fail for non-platformer levels
//         if (!level->isPlatformer() && level->m_personalBests != "") {
//             auto percent = level->m_newNormalPercent2.value();
//             auto fails = substring(level->m_personalBests, ",");
//             std::reverse(fails.begin(), fails.end());

//             for (auto fail : fails) {
//                 auto failNum = numFromString<int>(fail).unwrapOr(0);
//                 percent -= failNum;
//                 if (percent > -1 && percent < 100 && percent > worstFail) worstFail = percent;
//             }
//         }

//         /*if (Loader::get()->isModLoaded("elohmrow.death_tracker")) {
//                 // if death tracker is loaded, we can get more accurate info
//                 if (std::filesystem::exists(dirs::getGeodeDir() / "deathtracker" / std::to_string(levelID))) {
//                         auto data = file::readJson(dirs::getGeodeDir() / "deathtracker" / std::to_string(levelID) / "general.dt").unwrapOr(matjson::Value());
//                         auto meta = file::readJson(dirs::getGeodeDir() / "deathtracker" / std::to_string(levelID) / "metadata").unwrapOr(matjson::Value());

//                         attempts = (meta["attempts"].as<int>().unwrapOr(attempts) > 0) ? meta["attempts"].as<int>().unwrapOr(attempts) : attempts;

//                         for (auto lvl : meta["LinkedLevels"].as<std::vector<std::string>>().unwrapOr(std::vector<std::string>())) {
//                                 auto linkedData = file::readJson(dirs::getGeodeDir() / "deathtracker" / lvl / "general.dt").unwrapOr(matjson::Value());
//                                 auto linkedMeta = file::readJson(dirs::getGeodeDir() / "deathtracker" / lvl / "metadata").unwrapOr(matjson::Value());
//                                 attempts += linkedMeta["attempts"].as<int>().unwrapOr(0);
//                                 if (!level->isPlatformer()) {
//                                         auto best = linkedData["currentBest"].as<int>().unwrapOr(0);
//                                         auto newBests = linkedData["newBests"].as<std::vector<int>>().unwrapOr(std::vector<int>());
//                                         if (best < 100 && best >= worstFail) worstFail = best;
//                                         else worstFail = (newBests.size() > 1 && newBests[newBests.size() - 2] >= worstFail) ? newBests[newBests.size() - 2] : worstFail; // get second to last best since 100% is last
//                                 }
//                         }

//                         if (!level->isPlatformer()) {
//                                 auto best = data["currentBest"].as<int>().unwrapOr(0);
//                                 auto newBests = data["newBests"].as<std::vector<int>>().unwrapOr(std::vector<int>());
//                                 if (best < 100 && best >= worstFail) worstFail = best;
//                                 else worstFail = (newBests.size() > 1 && newBests[newBests.size() - 2] >= worstFail) ? newBests[newBests.size() - 2] : worstFail; // get second to last best since 100% is last
//                         }
//                 }
//         }*/

//         if (level->isPlatformer()) {
//             log::info("level: {}, id: {}, attempts: {}, completion time: {}", (level->m_levelName != "") ? level->m_levelName : "???", levelID, attempts, completionTime);
//         } else {
//             log::info("level: {}, id: {}, attempts: {}, worst fail: {}", (level->m_levelName != "") ? level->m_levelName : "???", levelID, attempts, worstFail);
//         }

//         res.push_back(GSVCompletionData{ .levelID = levelID, .attempts = attempts, .completionTime = completionTime, .worstFail = worstFail });
//     }

//     return res;
// }