#include "Common.h"
#include "StatementTypes.h"
#include <stdio.h>
#include <wchar.h>

using namespace aidiplo;

static const char* const kPlugin  = "AIDiploBlock";
static const char* const kVersion = "1.0.0";
static HookAPI* g_api = nullptr;

static const uintptr_t kRvaRequestSession = 0x187660;
static const char kPatRequestSession[] =
    "40 57 48 83 EC 30 48 8B F9 48 8B 0D ?? ?? ?? ?? E8 ?? ?? ?? ?? 48 8B C8 BA 66 8F 48 6B E8 ?? ?? ?? ?? 84 C0 "
    "0F 84 38 02 00 00 48 89 5C 24 40 48 8B 1D ?? ?? ?? ?? 48 8B CB E8 ?? ?? ?? ?? 84 C0 75 08 48 8B CB E8 ?? "
    "?? ?? ?? 8B 4F 14 E8 ?? ?? ?? ?? 48 8B C8 E8 ?? ?? ?? ?? 84 C0 0F 84 F3 01 00 00 8B 4F 14 E8 ?? ?? ?? ?? "
    "48 8B C8 E8 ?? ?? ?? ?? 84 C0 0F 84 DB 01 00 00 48 8D 15 ?? ?? ?? ?? 48 8B CF E8 ?? ?? ?? ?? 8B 4F 14 E8 "
    "?? ?? ?? ?? 48 8B C8 E8 ?? ?? ?? ?? 84 C0 75 55 8B 4F 18 E8 ?? ?? ?? ?? 48 8B C8 E8 ?? ?? ?? ?? 84 C0 75 "
    "41 83 7F 34 00 75 07 C7 47 34 4A 1C 9D 7E 48 8B 07 33 D2 48 8B CF FF 50 10 48 8D 15 ?? ?? ?? ?? 48 8B CF "
    "E8 ?? ?? ?? ?? 48 8B 07 BA 01 00 00 00 48 8B CF FF 10 48 8B 5C 24 40 B0 01 48 83 C4 30 5F C3";

struct Field { size_t at, next; };
static const Field kFContext[]    = { {0x00c, 0x010} };
static const Field kFGetCaps[]    = { {0x011, 0x015} };
static const Field kFHasCap[]     = { {0x01e, 0x022} };
static const Field kFConfig[]     = { {0x032, 0x036} };
static const Field kFIsHotseat[]  = { {0x03a, 0x03e} };
static const Field kFIsNetMp[]    = { {0x046, 0x04a} };
static const Field kFEditPlayer[] = { {0x04e, 0x052}, {0x066, 0x06a}, {0x08d, 0x091}, {0x0a1, 0x0a5} };
static const Field kFIsMajor[]    = { {0x056, 0x05a}, {0x06e, 0x072} };
static const Field kFLog[]        = { {0x085, 0x089}, {0x0d4, 0x0d8} };
static const Field kFIsHuman[]    = { {0x095, 0x099}, {0x0a9, 0x0ad} };

static const uint32_t kCapDiplomacy = 0x6b488f66;

static const uintptr_t kRvaRemovePendingDeal = 0x58bf70;
static const char kPatRemovePendingDeal[] =
    "48 8B 05 ?? ?? ?? ?? 4C 8B 05 ?? ?? ?? ?? 49 3B C0 74 62 39 08 75 05 39 50 04 74 06 48 83 C0 08 EB EC 48 "
    "8D 48 08 49 3B C8 73 3F 45 33 C9 4D 8B D0 4C 2B D1 49 83 C2 07 49 C1 EA 03 49 3B C8 4D 0F 47 D1 4D 85 D2 "
    "74 22 0F 1F 84 00 00 00 00 00 48 8B 48 08 49 FF C1 48 89 08 48 8D 40 08 4D 3B CA 75 ED 4C 8B 05 ?? ?? ?? "
    "?? 49 83 E8 08 4C 89 05 ?? ?? ?? ?? C3";

static const uintptr_t kRvaGetWorkingDeal = 0x58aa50;
static const char kPatGetWorkingDeal[] =
    "48 89 5C 24 08 48 89 74 24 10 57 48 83 EC 20 41 8B D8 8B F2 8B F9 E8 ?? ?? ?? ?? 83 FE 41 0F 83 91 00 00 "
    "00 48 8B 80 48 2B 00 00 83 3C B0 FF 0F 84 80 00 00 00 E8 ?? ?? ?? ?? 83 FB 41 73 76 48 8B 80 48 2B 00 00 "
    "83 3C 98 FF 74 69 8B D3 8B CE E8 ?? ?? ?? ?? 48 85 C0 74 5B 48 83 7C F8 08 00 48 8D 3C F8 75 3B 44 8B C3 "
    "48 8D 4C 24 48 8B D6 E8 ?? ?? ?? ?? 48 8B D0 48 8D 4F 08 E8 ?? ?? ?? ?? 48 8B 5C 24 48 48 85 DB 74 16 48 "
    "8D 4B 10 E8 ?? ?? ?? ?? BA 30 00 00 00 48 8B CB E8 ?? ?? ?? ?? 48 8B 47 08 48 8B 5C 24 30 48 8B 74 24 38 "
    "48 83 C4 20 5F C3 48 8B 5C 24 30 33 C0 48 8B 74 24 38 48 83 C4 20 5F C3";

static const uintptr_t kRvaEditItemByType = 0x57eef0;
static const char kPatEditItemByType[] =
    "48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 57 41 56 41 57 48 83 EC 20 48 8B 59 10 45 8B F9 4C 8B 71 18 "
    "41 8B F0 8B EA 49 3B DE 74 51 8B 7C 24 60 48 8B 0B 48 8B 01 FF 50 08 41 3B C7 75 36 48 8B 0B 39 69 28 75 "
    "05 39 71 2C 74 18 48 8B 01 FF 50 78 84 C0 74 1F 48 8B 0B 8B D5 E8 ?? ?? ?? ?? 3B C6 75 11 85 FF 74 31 48 "
    "8B 0B 48 8B 01 FF 50 10 3B F8 74 24 48 83 C3 08 49 3B DE 75 B3 33 C0 48 8B 5C 24 40 48 8B 6C 24 48 48 8B "
    "74 24 50 48 83 C4 20 41 5F 41 5E 5F C3 48 8B 03 EB E2";
static const uint32_t kHashDealAgreements = TypeHash("DEAL_ITEM_AGREEMENTS");
static const uint32_t kHashMakePeaceItem  = TypeHash("DIPLOACTION_MAKE_PEACE");
static_assert(TypeHash("DEAL_ITEM_AGREEMENTS") == 0x8bbf84ccu, "hash: DEAL_ITEM_AGREEMENTS (UpdateDiploModifiers)");
static_assert(TypeHash("DIPLOACTION_MAKE_PEACE") == 0x209afa81u, "hash: DIPLOACTION_MAKE_PEACE (UpdateDiploModifiers)");

static const size_t kOffStmtType = 0x08;
static const size_t kOffStmtFrom = 0x14;
static const size_t kOffStmtTo   = 0x18;
static const size_t kVtDelete    = 0x00;
static const int    kMaxPlayerId = 0x40;

static const uintptr_t kRvaLuaGetTurn = 0x6d6bb0;
static const char kPatLuaGetTurn[]    = "40 53 48 83 EC 20 48 8B D9 48 8B 0D ?? ?? ?? ?? E8 ?? ?? ?? ??";
static const Field kFGame             = { 0x0c, 0x10 };
static const Field kFGetTurn          = { 0x11, 0x15 };
static const char kPatGetTurn[]       = "8B 81 C0 00 00 00 C3";
static const size_t kOffGameTurn      = 0xc0;

typedef bool  (__fastcall* FnRequestSession)(void* stmt);
typedef void* (__fastcall* FnGetCaps)(void* context);
typedef bool  (__fastcall* FnHasCap)(void* caps, uint32_t capability);
typedef bool  (__fastcall* FnConfigTest)(void* config);
typedef void* (__fastcall* FnEditPlayer)(int id);
typedef bool  (__fastcall* FnPlayerTest)(void* player);
typedef void  (__fastcall* FnLog)(void* stmt, const char* text);
typedef void  (__fastcall* FnRemovePendingDeal)(int from, int to);
typedef void* (__fastcall* FnGetWorkingDeal)(uint64_t index, int from, int to);
typedef void* (__fastcall* FnEditItemByType)(void* deal, int a, int b, uint32_t itemType, uint32_t valueType);
typedef void* (__fastcall* FnDelete)(void* stmt, unsigned int flags);

static FnRequestSession    g_orig          = nullptr;
static void**              g_ppContext     = nullptr;
static FnGetCaps           g_getCaps       = nullptr;
static FnHasCap            g_hasCap        = nullptr;
static void**              g_ppConfig      = nullptr;
static FnConfigTest        g_isHotseat     = nullptr;
static FnConfigTest        g_isNetMp       = nullptr;
static FnEditPlayer        g_editPlayer    = nullptr;
static FnPlayerTest        g_isMajor       = nullptr;
static FnPlayerTest        g_isHuman       = nullptr;
static FnLog               g_dipLog        = nullptr;
static FnRemovePendingDeal g_removePending = nullptr;
static FnGetWorkingDeal    g_getWorkingDeal = nullptr;
static FnEditItemByType    g_editItemByType = nullptr;
static void**              g_ppGame        = nullptr;

static const char kDipLogBlocked[] = "Blocked by AIDiploBlock: no session, no pop-up";

static Mode g_mode[kGroupCount];
static const wchar_t* g_configPathOverride = nullptr;

template <typename T> static inline T Read(const void* base, size_t off) {
    T v;
    memcpy(&v, static_cast<const char*>(base) + off, sizeof(T));
    return v;
}

static int CurrentTurn() {
    if (!g_ppGame || !*g_ppGame) return -1;
    return Read<int>(*g_ppGame, kOffGameTurn);
}

static bool IsDealType(uint32_t hash) { return hash == kHashMakeDeal || hash == kHashMakeDemand; }

static bool IsPeaceDeal(int from, int to) {
    void* deal = g_getWorkingDeal(0, from, to);
    if (!deal) return false;
    return g_editItemByType(deal, from, to, kHashDealAgreements, kHashMakePeaceItem) != nullptr ||
           g_editItemByType(deal, to, from, kHashDealAgreements, kHashMakePeaceItem) != nullptr;
}

static bool __fastcall Detour_RequestSession(void* stmt) {
    if (!stmt) return g_orig(stmt);
    const StatementType* type = FindType(Read<uint32_t>(stmt, kOffStmtType));
    if (!type) return g_orig(stmt);

    const bool dealCanBePeace = type->hash == kHashMakeDeal;
    if (g_mode[type->group] != kModeBlock && !(dealCanBePeace && g_mode[kGroupPeace] == kModeBlock))
        return g_orig(stmt);

    const int from = Read<int>(stmt, kOffStmtFrom);
    const int to   = Read<int>(stmt, kOffStmtTo);
    if (from < 0 || from > kMaxPlayerId || to < 0 || to > kMaxPlayerId || from == to) return g_orig(stmt);

    void* config = *g_ppConfig;
    if (!config || g_isHotseat(config) || g_isNetMp(config)) return g_orig(stmt);
    void* context = *g_ppContext;
    if (!context || !g_hasCap(g_getCaps(context), kCapDiplomacy)) return g_orig(stmt);

    void* fromPlayer = g_editPlayer(from);
    void* toPlayer   = g_editPlayer(to);
    if (!fromPlayer || !toPlayer) return g_orig(stmt);
    if (!g_isMajor(fromPlayer) || g_isHuman(fromPlayer) || !g_isHuman(toPlayer)) return g_orig(stmt);

    const bool peace = dealCanBePeace && IsPeaceDeal(from, to);
    const Group group = peace ? kGroupPeace : type->group;
    if (g_mode[group] != kModeBlock) return g_orig(stmt);

    if (IsDealType(type->hash)) g_removePending(from, to);
    g_dipLog(stmt, kDipLogBlocked);
    void** vtbl = *static_cast<void***>(stmt);
    reinterpret_cast<FnDelete>(vtbl[kVtDelete / sizeof(void*)])(stmt, 1);
    g_api->Log("[%s] turn %d: blocked %s%s from player %d to player %d (%s)", kPlugin, CurrentTurn(), type->name,
               peace ? " (peace)" : "", from, to, kGroups[group].logName);
    return true;
}

static void ConfigPath(wchar_t* out, size_t cap) {
    out[0] = 0;
    if (g_configPathOverride) { wcsncpy_s(out, cap, g_configPathOverride, _TRUNCATE); return; }
    HMODULE self = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&ConfigPath), &self))
        return;
    const DWORD n = GetModuleFileNameW(self, out, static_cast<DWORD>(cap));
    if (n == 0 || n >= cap) { out[0] = 0; return; }
    wchar_t* slash = wcsrchr(out, L'\\');
    if (!slash) { out[0] = 0; return; }
    *(slash + 1) = 0;
    wcsncat_s(out, cap, L"AIDiploBlock.ini", _TRUNCATE);
}

static void LoadConfig() {
    wchar_t path[MAX_PATH * 2];
    ConfigPath(path, sizeof(path) / sizeof(path[0]));
    const bool exists = path[0] && GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;
    char utf8[MAX_PATH * 6];
    if (!path[0] || !WideCharToMultiByte(CP_UTF8, 0, path, -1, utf8, sizeof(utf8), nullptr, nullptr))
        strcpy_s(utf8, "?");
    g_api->Log("[%s] config: %s (%s)", kPlugin, utf8, exists ? "read" : "not found, built-in defaults");
    for (int g = 0; g < kGroupCount; ++g) {
        g_mode[g] = kGroups[g].defaultMode;
        if (!exists) continue;
        wchar_t value[32];
        GetPrivateProfileStringW(L"Groups", kGroups[g].iniKey, L"", value, 32, path);
        wchar_t* v = value;
        while (*v == L' ' || *v == L'\t') ++v;
        size_t n = wcslen(v);
        while (n && (v[n - 1] == L' ' || v[n - 1] == L'\t')) v[--n] = 0;
        if (!*v) continue;
        if (!_wcsicmp(v, L"block")) g_mode[g] = kModeBlock;
        else if (!_wcsicmp(v, L"popup")) g_mode[g] = kModePopup;
        else {
            char bad[96];
            if (!WideCharToMultiByte(CP_UTF8, 0, v, -1, bad, sizeof(bad), nullptr, nullptr)) strcpy_s(bad, "?");
            g_api->Log("[%s] config: [Groups] value '%s' for %s is neither popup nor block - using %s", kPlugin, bad,
                       kGroups[g].logName, kGroups[g].defaultMode == kModeBlock ? "block" : "popup");
        }
    }
}

static bool InImage(const HookImageInfo& img, const void* p) {
    const uintptr_t a = reinterpret_cast<uintptr_t>(p);
    return a >= img.base && a < img.base + img.imageSize;
}

template <size_t N>
static const unsigned char* Derive(const void* fn, const Field (&sites)[N], const HookImageInfo& img) {
    const unsigned char* t = RelTarget(fn, sites[0].at, sites[0].next);
    for (size_t i = 1; i < N; ++i)
        if (RelTarget(fn, sites[i].at, sites[i].next) != t) return nullptr;
    return InImage(img, t) ? t : nullptr;
}

static void ResolveTurn(const HookImageInfo& img) {
    g_ppGame = nullptr;
    Pattern pat, getter;
    if (!ParsePattern(kPatLuaGetTurn, &pat) || !ParsePattern(kPatGetTurn, &getter)) return;
    void* fn = g_api->ResolveByRvaEx(kHookImageGameCoreXP2, kRvaLuaGetTurn, kSectionImage);
    if (!fn || !MatchPattern(fn, pat)) return;
    const unsigned char* pp = RelTarget(fn, kFGame.at, kFGame.next);
    const unsigned char* get = RelTarget(fn, kFGetTurn.at, kFGetTurn.next);
    if (!InImage(img, pp) || !InImage(img, get) || !MatchPattern(get, getter)) return;
    g_ppGame = reinterpret_cast<void**>(const_cast<unsigned char*>(pp));
}

static void* ResolveWhole(const char* label, uintptr_t rva, const char* text) {
    static Pattern pat;
    if (!ParsePattern(text, &pat)) return nullptr;
    return ResolveVerified(g_api, kPlugin, label, rva, pat);
}

static int Refuse(const char* why) {
    g_api->Log("[%s] %s NOT hooking - %s; AI diplomacy stays vanilla", kPlugin, kVersion, why);
    return 0;
}

extern "C" __declspec(dllexport) int OnLoad(HookContext* ctx) {
    if (!HookContext_IsCompatible(ctx)) return 0;
    g_api = HookAPI_Resolve(ctx);
    if (!HookAPI_RequireAll(g_api, &HookAPI::Log, &HookAPI::InstallHook, &HookAPI::ResolveByRva,
                            &HookAPI::ResolveByRvaEx, &HookAPI::IsImageLoaded, &HookAPI::GetImageInfo))
        return 0;
    if (!g_api->IsImageLoaded(kHookImageGameCoreXP2)) return Refuse("GameCore XP2 is not the loaded ruleset");
    HookImageInfo img{};
    img.structSize = sizeof(img);
    if (!g_api->GetImageInfo(kHookImageGameCoreXP2, &img) || !img.base || !img.imageSize)
        return Refuse("no GameCore XP2 image info");

    LoadConfig();
    bool any = false;
    char groups[256] = "";
    for (int g = 0; g < kGroupCount; ++g) {
        any = any || g_mode[g] == kModeBlock;
        char item[48];
        sprintf_s(item, "%s%s=%s", g ? " " : "", kGroups[g].logName, g_mode[g] == kModeBlock ? "block" : "popup");
        strcat_s(groups, item);
    }
    if (!any) return Refuse("every group is popup in the config");

    void* fn = ResolveWhole("Diplomacy::Manager::RequestSession", kRvaRequestSession, kPatRequestSession);
    if (!fn) return Refuse("Diplomacy::Manager::RequestSession does not match game version 1.0.12.74");

    const unsigned char* context   = Derive(fn, kFContext, img);
    const unsigned char* getCaps   = Derive(fn, kFGetCaps, img);
    const unsigned char* hasCap    = Derive(fn, kFHasCap, img);
    const unsigned char* config    = Derive(fn, kFConfig, img);
    const unsigned char* isHotseat = Derive(fn, kFIsHotseat, img);
    const unsigned char* isNetMp   = Derive(fn, kFIsNetMp, img);
    const unsigned char* edit      = Derive(fn, kFEditPlayer, img);
    const unsigned char* isMajor   = Derive(fn, kFIsMajor, img);
    const unsigned char* log       = Derive(fn, kFLog, img);
    const unsigned char* isHuman   = Derive(fn, kFIsHuman, img);
    if (!context || !getCaps || !hasCap || !config || !isHotseat || !isNetMp || !edit || !isMajor || !log || !isHuman)
        return Refuse("call targets inside RequestSession are inconsistent");

    void* removePending = ResolveWhole("Deal::Manager::RemovePendingDeal", kRvaRemovePendingDeal, kPatRemovePendingDeal);
    void* workingDeal   = ResolveWhole("Deal::Manager::GetWorkingDeal", kRvaGetWorkingDeal, kPatGetWorkingDeal);
    void* editItem      = ResolveWhole("Deal::Instance::EditItemByType", kRvaEditItemByType, kPatEditItemByType);
    if (!removePending || !workingDeal || !editItem)
        return Refuse("a deal function does not match game version 1.0.12.74");

    g_ppContext      = reinterpret_cast<void**>(const_cast<unsigned char*>(context));
    g_getCaps        = reinterpret_cast<FnGetCaps>(getCaps);
    g_hasCap         = reinterpret_cast<FnHasCap>(hasCap);
    g_ppConfig       = reinterpret_cast<void**>(const_cast<unsigned char*>(config));
    g_isHotseat      = reinterpret_cast<FnConfigTest>(isHotseat);
    g_isNetMp        = reinterpret_cast<FnConfigTest>(isNetMp);
    g_editPlayer     = reinterpret_cast<FnEditPlayer>(edit);
    g_isMajor        = reinterpret_cast<FnPlayerTest>(isMajor);
    g_dipLog         = reinterpret_cast<FnLog>(log);
    g_isHuman        = reinterpret_cast<FnPlayerTest>(isHuman);
    g_removePending  = reinterpret_cast<FnRemovePendingDeal>(removePending);
    g_getWorkingDeal = reinterpret_cast<FnGetWorkingDeal>(workingDeal);
    g_editItemByType = reinterpret_cast<FnEditItemByType>(editItem);
    ResolveTurn(img);

    if (!g_api->InstallHook(fn, reinterpret_cast<void*>(&Detour_RequestSession), reinterpret_cast<void**>(&g_orig)) ||
        !g_orig)
        return Refuse("InstallHook failed");

    g_api->Log("[%s] %s loaded: hooked Diplomacy::Manager::RequestSession at %p; groups: %s; turn in log: %s",
               kPlugin, kVersion, fn, groups, g_ppGame ? "yes" : "unavailable");
    return 1;
}

extern "C" __declspec(dllexport) void OnUnload() {

}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) DisableThreadLibraryCalls(module);
    return TRUE;
}
