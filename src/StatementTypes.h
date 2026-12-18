#pragma once
#include <stdint.h>

namespace aidiplo {

constexpr uint32_t Crc32Table(uint32_t c) {
    for (int k = 0; k < 8; ++k) c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : (c >> 1);
    return c;
}
constexpr uint32_t TypeHash(const char* s) {
    uint32_t c = 0xFFFFFFFFu;
    while (*s) c = Crc32Table((c ^ static_cast<unsigned char>(*s++)) & 0xFFu) ^ (c >> 8);
    return c;
}

static_assert(TypeHash("MAKE_DEAL") == 0x84e9dc8au, "hash: MAKE_DEAL (Deal::Manager::SendWorkingDeal)");
static_assert(TypeHash("MAKE_DEMAND") == 0x134ca13eu, "hash: MAKE_DEMAND (Deal::Manager::SendWorkingDeal)");
static_assert(TypeHash("DIPLOMATIC_KUDO") == 0x3bde59e3u, "hash: DIPLOMATIC_KUDO (Player::Diplomacy::SendKudoTo)");

static const uint32_t kHashMakeDeal   = TypeHash("MAKE_DEAL");
static const uint32_t kHashMakeDemand = TypeHash("MAKE_DEMAND");

enum Mode : int { kModePopup = 0, kModeBlock = 1 };

enum Group : int {
    kGroupTrade = 0,
    kGroupPeace,
    kGroupDelegation,
    kGroupAlliance,
    kGroupDenounce,
    kGroupPraise,
    kGroupWar,
    kGroupFirstMeet,
    kGroupCount
};

struct GroupInfo {
    const wchar_t* iniKey;
    const char*    logName;
    Mode           defaultMode;
};
static const GroupInfo kGroups[kGroupCount] = {
    { L"Trade",                   "trade",      kModeBlock },
    { L"Peace",                   "peace",      kModePopup },
    { L"DelegationEmbassyFriend", "delegation", kModePopup },
    { L"AllianceOpenBorders",     "alliance",   kModeBlock },
    { L"DenounceWarnings",        "denounce",   kModeBlock },
    { L"Praise",                  "praise",     kModeBlock },
    { L"WarDefeat",               "war",        kModePopup },
    { L"FirstMeet",               "firstmeet",  kModePopup },
};

struct StatementType {
    const char* name;
    uint32_t    hash;
    Group       group;
};
#define AIDIPLO_T(name, group) { name, TypeHash(name), group }
static const StatementType kTypes[] = {

    AIDIPLO_T("MAKE_DEAL", kGroupTrade),
    AIDIPLO_T("MAKE_DEMAND", kGroupTrade),

    AIDIPLO_T("MAKE_PEACE", kGroupPeace),

    AIDIPLO_T("DIPLOMATIC_DELEGATION", kGroupDelegation),
    AIDIPLO_T("RESIDENT_EMBASSY", kGroupDelegation),
    AIDIPLO_T("DECLARE_FRIEND", kGroupDelegation),

    AIDIPLO_T("MAKE_ALLIANCE", kGroupAlliance),
    AIDIPLO_T("RENEW_ALLIANCE", kGroupAlliance),
    AIDIPLO_T("OPEN_BORDERS", kGroupAlliance),

    AIDIPLO_T("DENOUNCE", kGroupDenounce),
    AIDIPLO_T("DIPLOMATIC_WARNING", kGroupDenounce),
    AIDIPLO_T("DIPLOMATIC_HIDDEN_AGENDA_WARNING", kGroupDenounce),
    AIDIPLO_T("WARNING_DONT_SETTLE_NEAR_ME", kGroupDenounce),
    AIDIPLO_T("WARNING_TOO_MANY_TROOPS_NEAR_ME", kGroupDenounce),
    AIDIPLO_T("WARNING_STOP_SPYING_ON_ME", kGroupDenounce),
    AIDIPLO_T("WARNING_STOP_DIGGING_UP_ARTIFACTS", kGroupDenounce),
    AIDIPLO_T("WARNING_STOP_CONVERTING_MY_CITIES", kGroupDenounce),

    AIDIPLO_T("DIPLOMATIC_KUDO", kGroupPraise),
    AIDIPLO_T("DIPLOMATIC_HIDDEN_AGENDA_KUDO", kGroupPraise),

    AIDIPLO_T("DECLARE_SURPRISE_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_FORMAL_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_HOLY_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_LIBERATION_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_RECONQUEST_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_PROTECTORATE_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_COLONIAL_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_TERRITORIAL_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_GOLDEN_AGE_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_EMERGENCY_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_WAR_OF_RETRIBUTION", kGroupWar),
    AIDIPLO_T("DECLARE_IDEOLOGICAL_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_JOINT_FORMAL_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_JOINT_HOLY_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_JOINT_LIBERATION_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_JOINT_RECONQUEST_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_JOINT_PROTECTORATE_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_JOINT_COLONIAL_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_JOINT_TERRITORIAL_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_JOINT_GOLDEN_AGE_WAR", kGroupWar),
    AIDIPLO_T("DECLARE_JOINT_WAR_OF_RETRIBUTION", kGroupWar),
    AIDIPLO_T("DECLARE_JOINT_IDEOLOGICAL_WAR", kGroupWar),

    AIDIPLO_T("FIRST_MEET_NEAR_RECIPIENT", kGroupFirstMeet),
    AIDIPLO_T("FIRST_MEET_VISIT_RECIPIENT", kGroupFirstMeet),
    AIDIPLO_T("FIRST_MEET_NEAR_INITIATOR", kGroupFirstMeet),
    AIDIPLO_T("FIRST_MEET_NO_MANS", kGroupFirstMeet),
    AIDIPLO_T("FIRST_MEET_NO_MANS_INFO_EXCHANGE", kGroupFirstMeet),
};
#undef AIDIPLO_T

static inline const StatementType* FindType(uint32_t hash) {
    for (const StatementType& t : kTypes)
        if (t.hash == hash) return &t;
    return nullptr;
}

}
