#pragma once

#include "features.hpp"
#include "debug.hpp"

import std;

namespace slk {

enum class EDiagnostic : u8 {
    ERROR,
    WARNING,
    INFO,
};

inline constexpr u8 DIAGNOSTIC_LEVEL_DEFAULT = 0;
inline constexpr u8 DIAGNOSTIC_LEVEL_VERBOSE = 5;
inline u8 g_max_diagnostic_level = 5;

using DiagnosticHandler = void (*)(void*, EDiagnostic, u8 level, u32 line, std::string_view file, std::string_view condition, std::string_view msg);

void setDiagnosticHandler(DiagnosticHandler hdl, void* user_data);

#if sb_feature_enabled(DIAGNOSTICS_CHECKS) || sb_feature_enabled(DIAGNOSTICS_LOGS)

namespace details {

    struct DiagnosticCtx {
        EDiagnostic const m_type;
        u8 const m_level;
        std::source_location const m_loc;
        char const* const m_cond_str;
    };

    void logDiagnosticFmt(DiagnosticCtx const& ctx, std::string_view fmt, std::format_args args);

    template <typename... Args>
    void logDiagnostic(DiagnosticCtx const& ctx, std::format_string<Args...> fmt, Args&&... args) {
        logDiagnosticFmt(ctx, fmt.get(), std::make_format_args(args...));
    }

    void logDiagnostic(DiagnosticCtx const& ctx);
} // namespace details
#endif

} // namespace slk

#if sb_feature_enabled(DIAGNOSTICS_CHECKS)

#    define sb_assert(cond, ...)                                                                                                                     \
        static_cast<void>(!(cond) && (slk::details::logDiagnostic(slk::details::DiagnosticCtx{.m_type = slk::EDiagnostic::ERROR,                     \
                                                                                              .m_level = slk::DIAGNOSTIC_LEVEL_DEFAULT,              \
                                                                                              .m_loc = std::source_location::current(),              \
                                                                                              .m_cond_str = #cond} __VA_OPT__(, ) __VA_ARGS__),      \
                                      sb_debugbreak_if_debugging(), std::abort(), true))

#    define sb_warn(cond, ...)                                                                                                                       \
        static_cast<void>(!(cond) && (slk::details::logDiagnostic(slk::details::DiagnosticCtx{.m_type = slk::EDiagnostic::WARNING,                   \
                                                                                              .m_level = slk::DIAGNOSTIC_LEVEL_DEFAULT,              \
                                                                                              .m_loc = std::source_location::current(),              \
                                                                                              .m_cond_str = #cond} __VA_OPT__(, ) __VA_ARGS__),      \
                                      sb_debugbreak_if_debugging(), true))

#    define sb_verify(cond, ...)                                                                                                                     \
        static_cast<void>(!(cond) && (slk::details::logDiagnostic(slk::details::DiagnosticCtx{.m_type = slk::EDiagnostic::WARNING,                   \
                                                                                              .m_level = slk::DIAGNOSTIC_LEVEL_DEFAULT,              \
                                                                                              .m_loc = std::source_location::current(),              \
                                                                                              .m_cond_str = #cond} __VA_OPT__(, ) __VA_ARGS__),      \
                                      sb_debugbreak_if_debugging(), true))

#    define sb_expected(cond, ...)                                                                                                                   \
        (cond) || (slk::details::logDiagnostic(slk::details::DiagnosticCtx{.m_type = slk::EDiagnostic::WARNING,                                      \
                                                                           .m_level = slk::DIAGNOSTIC_LEVEL_DEFAULT,                                 \
                                                                           .m_loc = std::source_location::current(),                                 \
                                                                           .m_cond_str = #cond} __VA_OPT__(, ) __VA_ARGS__),                         \
                   sb_debugbreak_if_debugging(), false)

#    define sb_unexpected(cond, ...)                                                                                                                 \
        (cond) && (slk::details::logDiagnostic(slk::details::DiagnosticCtx{.m_type = slk::EDiagnostic::WARNING,                                      \
                                                                           .m_level = slk::DIAGNOSTIC_LEVEL_DEFAULT,                                 \
                                                                           .m_loc = std::source_location::current(),                                 \
                                                                           .m_cond_str = #cond} __VA_OPT__(, ) __VA_ARGS__),                         \
                   sb_debugbreak_if_debugging(), true)

#else

#    define sb_assert(cond, ...)

#    define sb_warn(cond, ...)

#    define sb_verify(cond, ...) cond

#    define sb_expected(cond, ...) cond

#    define sb_unexpected(cond, ...) cond

#endif

#if sb_feature_enabled(DIAGNOSTICS_LOGS)

#    define sb_logw(msg, ...)                                                                                                                        \
        slk::details::logDiagnostic(slk::details::DiagnosticCtx{.m_type = slk::EDiagnostic::WARNING,                                                 \
                                                                .m_level = slk::DIAGNOSTIC_LEVEL_DEFAULT,                                            \
                                                                .m_loc = std::source_location::current(),                                            \
                                                                .m_cond_str = nullptr},                                                              \
                                    msg, ##__VA_ARGS__)

#    define sb_loge(msg, ...)                                                                                                                        \
        slk::details::logDiagnostic(slk::details::DiagnosticCtx{.m_type = slk::EDiagnostic::ERROR,                                                   \
                                                                .m_level = slk::DIAGNOSTIC_LEVEL_DEFAULT,                                            \
                                                                .m_loc = std::source_location::current(),                                            \
                                                                .m_cond_str = nullptr},                                                              \
                                    msg, ##__VA_ARGS__)

#    define sb_logi(msg, ...)                                                                                                                        \
        slk::details::logDiagnostic(slk::details::DiagnosticCtx{.m_type = slk::EDiagnostic::INFO,                                                    \
                                                                .m_level = slk::DIAGNOSTIC_LEVEL_DEFAULT,                                            \
                                                                .m_loc = std::source_location::current(),                                            \
                                                                .m_cond_str = nullptr},                                                              \
                                    msg, ##__VA_ARGS__)

#    define sb_logv(lvl, msg, ...)                                                                                                                   \
        do {                                                                                                                                         \
            static_assert(lvl <= 5);                                                                                                                 \
            if (lvl <= slk::g_max_diagnostic_level) {                                                                                                \
                slk::details::logDiagnostic(                                                                                                         \
                    slk::details::DiagnosticCtx{                                                                                                     \
                        .m_type = slk::EDiagnostic::INFO, .m_level = lvl, .m_loc = std::source_location::current(), .m_cond_str = nullptr},          \
                    msg, ##__VA_ARGS__);                                                                                                             \
            }                                                                                                                                        \
        } while (false)

#    define sb_log(diag, lvl, msg, ...)                                                                                                              \
        do {                                                                                                                                         \
            static_assert(lvl <= 5);                                                                                                                 \
            if (lvl <= slk::g_max_diagnostic_level) {                                                                                                \
                slk::details::logDiagnostic(                                                                                                         \
                    slk::details::DiagnosticCtx{.m_type = diag, .m_level = lvl, .m_loc = std::source_location::current(), .m_cond_str = nullptr},    \
                    msg, ##__VA_ARGS__);                                                                                                             \
            }                                                                                                                                        \
        } while (false)

#else

#    define sb_log(diag, lvl, msg, ...)

#    define sb_logv(lvl, msg, ...)

#    define sb_logi(msg, ...)

#    define sb_logw(msg, ...)

#    define sb_loge(msg, ...)

#endif
