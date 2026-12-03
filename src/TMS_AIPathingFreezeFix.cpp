// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 cashboxs
// TMS project material. GPLv3 Section 7 terms: see ADDITIONAL_TERMS.md.
// Third-party material retains its own terms; see THIRD_PARTY_NOTICES.md.
// Modified 2026-12-03: Modern NG build, startup diagnostics and GOG runtime support.

#include "PCH.h"
#include "PluginInfo.h"
#include "RuntimeSupport.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <limits>

namespace
{
<<<<<<< HEAD
    const auto& kVersion = TMS::PluginInfo::kVersion;
    constexpr auto kLogLevel = spdlog::level::info;
    constexpr std::size_t kTrampolineSize = 14;
=======
    constexpr auto kVersion = "1.1";
>>>>>>> ef0e76d5f3c5e8de4bbcfaa2dcc4095f4a8b62b4
    constexpr std::size_t kCallSize = 5;
    constexpr std::size_t kAngleValidationWindow = 0xA0;
    constexpr std::uint64_t kDetailedRepairLimit = 3;
    constexpr ULONGLONG kSummaryIntervalMs = 60'000;

    struct Float3
    {
        float x{ 0.0f };
        float y{ 0.0f };
        float z{ 0.0f };
    };

    static_assert(sizeof(Float3) == sizeof(float) * 3);
    static_assert(std::numeric_limits<float>::is_iec559);

    using ProducerFn = bool (*)(void*, void*);

    std::atomic<std::uint64_t> g_repairCount{ 0 };
    std::atomic<std::uint64_t> g_lastSummaryRepairCount{ kDetailedRepairLimit };
    std::atomic<ULONGLONG> g_lastSummaryTick{ 0 };

    bool IsFiniteFloat(float value) noexcept
    {
        const auto bits = std::bit_cast<std::uint32_t>(value);
        return (bits & 0x7F800000u) != 0x7F800000u;
    }

    bool InRange(std::uintptr_t address, std::uintptr_t begin, std::size_t size) noexcept
    {
        return address >= begin && address - begin < size;
    }

    std::uintptr_t ResolveCallTarget(std::uintptr_t callsite) noexcept
    {
        std::int32_t displacement = 0;
        std::memcpy(&displacement, reinterpret_cast<const void*>(callsite + 1), sizeof(displacement));
        return static_cast<std::uintptr_t>(
            static_cast<std::intptr_t>(callsite + kCallSize) + static_cast<std::intptr_t>(displacement));
    }

    bool HasAngleLoop(std::uintptr_t function, std::uintptr_t textBegin, std::size_t textSize) noexcept
    {
        static constexpr std::array<std::uint8_t, 9> pattern{
            0xF3, 0x0F, 0x58, 0xC6, 0x0F, 0x2F, 0xC7, 0x72, 0xF7
        };

        if (!InRange(function, textBegin, textSize)) {
            return false;
        }

        const auto available = textSize - static_cast<std::size_t>(function - textBegin);
        const auto window = (std::min)(available, kAngleValidationWindow);
        if (window < pattern.size()) {
            return false;
        }

        const auto* bytes = reinterpret_cast<const std::uint8_t*>(function);
        for (std::size_t i = 0; i + pattern.size() <= window; ++i) {
            if (std::memcmp(bytes + i, pattern.data(), pattern.size()) == 0) {
                return true;
            }
        }

        return false;
    }

    bool HasRipRelativeMovss(std::uintptr_t begin, std::uintptr_t end) noexcept
    {
        if (end <= begin || end - begin < 8) {
            return false;
        }

        const auto* bytes = reinterpret_cast<const std::uint8_t*>(begin);
        const auto size = static_cast<std::size_t>(end - begin);
        for (std::size_t i = 0; i + 8 <= size; ++i) {
            if (bytes[i] == 0xF3 &&
                bytes[i + 1] == 0x0F &&
                bytes[i + 2] == 0x10 &&
                (bytes[i + 3] & 0xC7) == 0x05) {
                return true;
            }
        }

        return false;
    }

<<<<<<< HEAD
=======
    // AE pattern (1.6.x): lea rdx,[rbp+XX] / lea rcx,[rsp+..] before producer,
    // lea rcx,[rbp+XX] before angle. SE 1.5.97 uses rsp-relative locals instead.
>>>>>>> ef0e76d5f3c5e8de4bbcfaa2dcc4095f4a8b62b4
    bool MatchProducerCallAE(
        std::uintptr_t angleCall,
        std::uintptr_t textBegin,
        std::size_t textSize,
        std::uintptr_t& producerCall) noexcept
    {
        producerCall = 0;

        if (!InRange(angleCall, textBegin, textSize) || angleCall < textBegin + 40) {
            return false;
        }

        const auto* angle = reinterpret_cast<const std::uint8_t*>(angleCall);
        if (angle[-4] != 0x48 || angle[-3] != 0x8D || angle[-2] != 0x4D) {
            return false;
        }

        const auto localDisplacement = angle[-1];
        const auto searchBegin = angleCall - 40;
        const auto searchEnd = angleCall - 9;

        for (auto candidate = searchBegin; candidate <= searchEnd; ++candidate) {
            const auto* call = reinterpret_cast<const std::uint8_t*>(candidate);
            if (*call != 0xE8 || candidate < textBegin + 9) {
                continue;
            }

            const auto* prefix = call - 9;
            if (prefix[0] != 0x48 ||
                prefix[1] != 0x8D ||
                prefix[2] != 0x55 ||
                prefix[4] != 0x48 ||
                prefix[5] != 0x8D ||
                prefix[6] != 0x4C ||
                prefix[7] != 0x24 ||
                prefix[3] != localDisplacement) {
                continue;
            }

            const auto middleBegin = candidate + kCallSize;
            const auto middleEnd = angleCall - 4;
            if (middleEnd <= middleBegin || middleEnd - middleBegin > 24) {
                continue;
            }

            if (!HasRipRelativeMovss(middleBegin, middleEnd)) {
                continue;
            }

            producerCall = candidate;
            return true;
        }

        return false;
    }

<<<<<<< HEAD
=======
    // ponytail: SE 1.5.97 pattern only, add when another runtime needs its own shape.
    // Verified on decrypted 1.5.97: producer callsite SkyrimSE.exe+0x10BDEAD,
    // angle callsite SkyrimSE.exe+0x10BDEBF, angle SkyrimSE.exe+0xC51F70 (REL ID 68820).
    // Sequence: lea rdx,[rsp+XX] / mov rcx,rax / call producer /
    // movss xmm,[RIP] / lea rcx,[rsp+XX] / call angle. Return value ignored by caller.
>>>>>>> ef0e76d5f3c5e8de4bbcfaa2dcc4095f4a8b62b4
    bool MatchProducerCallSE(
        std::uintptr_t angleCall,
        std::uintptr_t textBegin,
        std::size_t textSize,
        std::uintptr_t& producerCall) noexcept
    {
        producerCall = 0;

        if (!InRange(angleCall, textBegin, textSize) || angleCall < textBegin + 40) {
            return false;
        }

        const auto* angle = reinterpret_cast<const std::uint8_t*>(angleCall);
        if (angle[-5] != 0x48 || angle[-4] != 0x8D || angle[-3] != 0x4C || angle[-2] != 0x24) {
            return false;
        }

        const auto rspDisplacement = angle[-1];
        const auto searchBegin = angleCall - 40;
        const auto searchEnd = angleCall - 9;

        for (auto candidate = searchBegin; candidate <= searchEnd; ++candidate) {
            const auto* call = reinterpret_cast<const std::uint8_t*>(candidate);
            if (*call != 0xE8 || candidate < textBegin + 8) {
                continue;
            }

<<<<<<< HEAD
=======
            // lea rdx,[rsp+YY] with YY == angle's rsp displacement,
            // followed by mov rcx,rax (source pointer forwarded from entry rdx).
>>>>>>> ef0e76d5f3c5e8de4bbcfaa2dcc4095f4a8b62b4
            const auto* prefix = call - 8;
            if (prefix[0] != 0x48 || prefix[1] != 0x8D || prefix[2] != 0x54 || prefix[3] != 0x24 ||
                prefix[4] != rspDisplacement || prefix[5] != 0x48 || prefix[6] != 0x8B ||
                prefix[7] != 0xC8) {
                continue;
            }

            const auto middleBegin = candidate + kCallSize;
            const auto middleEnd = angleCall - 5;
            if (middleEnd <= middleBegin || middleEnd - middleBegin > 24) {
                continue;
            }

            if (!HasRipRelativeMovss(middleBegin, middleEnd)) {
                continue;
            }

            producerCall = candidate;
            return true;
        }

        return false;
    }

    bool MatchProducerCall(
        std::uintptr_t angleCall,
        std::uintptr_t textBegin,
        std::size_t textSize,
        std::uintptr_t& producerCall) noexcept
    {
<<<<<<< HEAD
        if (REL::Module::IsAE()) {
            return MatchProducerCallAE(angleCall, textBegin, textSize, producerCall);
        }

=======
        if (MatchProducerCallAE(angleCall, textBegin, textSize, producerCall)) {
            return true;
        }
>>>>>>> ef0e76d5f3c5e8de4bbcfaa2dcc4095f4a8b62b4
        return MatchProducerCallSE(angleCall, textBegin, textSize, producerCall);
    }

    std::uintptr_t FindVulnerableCallsite(
        std::uintptr_t angleFunction,
        std::uintptr_t textBegin,
        std::size_t textSize,
        std::size_t& matchCount) noexcept
    {
        matchCount = 0;
        std::uintptr_t result = 0;

        if (!textBegin || textSize < kCallSize) {
            return 0;
        }

        const auto* bytes = reinterpret_cast<const std::uint8_t*>(textBegin);
        for (std::size_t i = 0; i + kCallSize <= textSize; ++i) {
            if (bytes[i] != 0xE8) {
                continue;
            }

            const auto angleCall = textBegin + i;
            if (ResolveCallTarget(angleCall) != angleFunction) {
                continue;
            }

            std::uintptr_t producerCall = 0;
            if (!MatchProducerCall(angleCall, textBegin, textSize, producerCall)) {
                continue;
            }

            ++matchCount;
            result = producerCall;
            i += kCallSize - 1;
        }

        return matchCount == 1 ? result : 0;
    }

    bool IsExecutableAddress(std::uintptr_t address) noexcept
    {
        MEMORY_BASIC_INFORMATION info{};
        if (!address || ::VirtualQuery(reinterpret_cast<const void*>(address), &info, sizeof(info)) == 0) {
            return false;
        }

        if (info.State != MEM_COMMIT || (info.Protect & PAGE_GUARD) != 0 || (info.Protect & PAGE_NOACCESS) != 0) {
            return false;
        }

        const auto protect = info.Protect & 0xFF;
        return protect == PAGE_EXECUTE ||
               protect == PAGE_EXECUTE_READ ||
               protect == PAGE_EXECUTE_READWRITE ||
               protect == PAGE_EXECUTE_WRITECOPY;
    }

    void LogRepair(std::uint64_t repairCount) noexcept
    {
        if (repairCount <= kDetailedRepairLimit) {
            try {
                spdlog::warn(
                    "AI FREEZE FIX repair={} replacement=[0,0,0]",
                    repairCount);
            } catch (...) {
            }
            return;
        }

        const auto now = ::GetTickCount64();
        auto last = g_lastSummaryTick.load(std::memory_order_relaxed);
        if (now - last < kSummaryIntervalMs) {
            return;
        }

        if (!g_lastSummaryTick.compare_exchange_strong(
                last,
                now,
                std::memory_order_relaxed,
                std::memory_order_relaxed)) {
            return;
        }

        const auto total = g_repairCount.load(std::memory_order_relaxed);
        const auto previous = g_lastSummaryRepairCount.exchange(total, std::memory_order_relaxed);
        if (total <= previous) {
            return;
        }

        try {
            spdlog::info(
                "AI FREEZE FIX summary totalRepairs={} repairsLastInterval={}",
                total,
                total - previous);
        } catch (...) {
        }
    }

    struct FixHook
    {
        static bool Thunk(void* source, void* output) noexcept
        {
            const bool result = Original(source, output);
            if (result || !output) {
                return result;
            }

            Float3 value{};
            std::memcpy(&value, output, sizeof(value));
            if (IsFiniteFloat(value.x) && IsFiniteFloat(value.y)) {
                return result;
            }

            const Float3 safe{};
            std::memcpy(output, &safe, sizeof(safe));
            const auto repairCount = g_repairCount.fetch_add(1, std::memory_order_relaxed) + 1;
            LogRepair(repairCount);
            return result;
        }

        static bool Install()
        {
            if (REL::Module::IsVR()) {
                spdlog::critical("AI Pathing Freeze Fix v{} does not support VR.", kVersion.string());
                return false;
            }

            const REL::RelocationID angleID{ 68820, 70172 };
            spdlog::info("AI Pathing Freeze Fix resolving angle relocation ID={}", angleID.id());
            const REL::Relocation<std::uintptr_t> angleFunction{ angleID };
            const auto angleAddress = angleFunction.address();
            const auto& module = REL::Module::get();
            const auto text = module.segment(REL::Segment::textx);
            const auto textBegin = text.address();
            const auto textSize = text.size();

            if (!textBegin || textSize < kCallSize || !angleAddress) {
                spdlog::critical(
                    "AI Pathing Freeze Fix v{} install failed: invalid text segment or angle relocation.",
                    kVersion.string());
                return false;
            }

            spdlog::info("AI Pathing Freeze Fix angle=0x{:X} text=0x{:X} size=0x{:X}",
                angleAddress, textBegin, textSize);

            if (!HasAngleLoop(angleAddress, textBegin, textSize)) {
                spdlog::critical(
                    "AI Pathing Freeze Fix v{} install refused: angle routine validation failed for runtime {}.",
                    kVersion.string(),
                    module.version().string());
                return false;
            }

            spdlog::info("AI Pathing Freeze Fix angle loop validated; scanning {} caller pattern",
                REL::Module::IsAE() ? "AE" : "SE");

            std::size_t matchCount = 0;
            const auto callsite = FindVulnerableCallsite(angleAddress, textBegin, textSize, matchCount);
            if (!callsite) {
                spdlog::critical(
                    "AI Pathing Freeze Fix v{} install refused: vulnerable callsite matches={} runtime={}.",
                    kVersion.string(),
                    matchCount,
                    module.version().string());
                return false;
            }

            const auto originalTarget = ResolveCallTarget(callsite);
            if (originalTarget == angleAddress || !IsExecutableAddress(originalTarget)) {
                spdlog::critical(
                    "AI Pathing Freeze Fix v{} install refused: original call target is not executable.",
                    kVersion.string());
                return false;
            }

            auto& trampoline = SKSE::GetTrampoline();
            if (trampoline.free_size() < kTrampolineSize) {
                spdlog::critical("AI Pathing Freeze Fix install refused: insufficient trampoline capacity.");
                return false;
            }

            spdlog::info("AI Pathing Freeze Fix unique caller validated: callsite=0x{:X} original=0x{:X}",
                callsite, originalTarget);
            if (*reinterpret_cast<const std::uint8_t*>(callsite) != 0xE8 ||
                ResolveCallTarget(callsite) != originalTarget) {
                spdlog::critical("AI Pathing Freeze Fix install refused: callsite changed before patch.");
                return false;
            }

            Original = reinterpret_cast<ProducerFn>(originalTarget);
            g_lastSummaryTick.store(::GetTickCount64(), std::memory_order_relaxed);
            trampoline.write_call<5>(callsite, Thunk);

            spdlog::info(
                "AI Pathing Freeze Fix v{} installed runtime={} kind={} callsite=SkyrimSE.exe+0x{:X} angle=SkyrimSE.exe+0x{:X}.",
                kVersion.string(),
                module.version().string(),
                REL::Module::IsAE() ? "AE" : "SE",
                callsite - module.base(),
                angleAddress - module.base());
            return true;
        }

        static inline ProducerFn Original{ nullptr };
    };
}

namespace RuntimeSupport = TMS::RuntimeSupport;

SKSE_PLUGIN_VERSION = []() constexpr {
    SKSE::PluginVersionData data{};
    data.PluginVersion(TMS::PluginInfo::kVersion);
    data.PluginName(TMS::PluginInfo::kName);
    data.AuthorName(TMS::PluginInfo::kAuthor);
    data.UsesNoStructs();
    data.UsesUpdatedStructs();
    data.CompatibleVersions({RuntimeSupport::kSE, RuntimeSupport::kAE, RuntimeSupport::kGOG, RuntimeSupport::kModern});
    data.MinimumRequiredXSEVersion(RuntimeSupport::kMinSESKSE);
    return data;
}();

SKSE_PLUGIN_QUERY(SKSE::QueryInterface* skse, SKSE::PluginInfo* info)
{
    if (!skse || !info || skse->IsEditor() ||
        !RuntimeSupport::Accepts(skse->RuntimeVersion(), skse->SKSEVersion())) {
        return false;
    }
    info->infoVersion = SKSE::PluginInfo::kVersion;
    info->name = TMS::PluginInfo::kName;
    info->version = SKSEPlugin_Version.pluginVersion;
    return true;
}

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* skse)
{
    if (!skse || skse->IsEditor() ||
        !RuntimeSupport::Accepts(skse->RuntimeVersion(), skse->SKSEVersion())) {
        return false;
    }

    SKSE::Init(skse, { .logLevel = kLogLevel, .trampoline = true, .trampolineSize = kTrampolineSize });

    const auto runtime = REL::Module::get().version();
    if (!RuntimeSupport::IsSupported(runtime) || runtime != skse->RuntimeVersion()) {
        spdlog::error("Unsupported or mismatched runtime {}; targets: {}",
            runtime.string(), RuntimeSupport::kSupported);
        return false;
    }

    spdlog::info("AI Pathing Freeze Fix v{} loading runtime={} kind={} SKSE={} NG=12.1.0",
        kVersion.string(), runtime.string(), REL::Module::IsAE() ? "AE" : "SE",
        REL::Version::unpack(skse->SKSEVersion()).string());

    return FixHook::Install();
}
