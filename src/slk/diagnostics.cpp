#include "diagnostics.hpp"

#if sb_feature_enabled(DIAGNOSTICS_CHECKS) || sb_feature_enabled(DIAGNOSTICS_LOGS)

import std;

namespace slk {

namespace {
    DiagnosticHandler g_diag_handler{};
    void * g_diag_handler_data{};
} // namespace

void setDiagnosticHandler(DiagnosticHandler hdl, void* user_data) {
    g_diag_handler = hdl;
    g_diag_handler_data = user_data;
}

namespace details {

    thread_local char g_log_buffer[1024];

    constexpr char const* DIAG_STR[] = {
        "ERROR",
        "WARNING",
        "INFO",
    };

    struct BoundedCharOut {
        using difference_type = std::ptrdiff_t;

        char* m_cur;
        char* m_end;

        BoundedCharOut& operator=(char c) {
            if (m_cur != m_end) {
                *m_cur++ = c;
            }
            return *this;
        }
        BoundedCharOut& operator*() {
            return *this;
        }
        BoundedCharOut& operator++() {
            return *this;
        }
        BoundedCharOut operator++(int) {
            return *this;
        }
    };

    void logDiagnosticFmt(DiagnosticCtx const& ctx, std::string_view fmt, std::format_args args) {
        // keep the last byte for the null terminator
        BoundedCharOut out{g_log_buffer, g_log_buffer + sizeof(g_log_buffer) - 1};
        out = std::vformat_to(out, fmt, args);
        *out.m_cur = '\0';

        std::string_view const diag_msg{g_log_buffer, out.m_cur};

        if (ctx.m_cond_str) {
            if (g_diag_handler)
                (*g_diag_handler)(g_diag_handler_data, ctx.m_type, ctx.m_level, ctx.m_loc.line(), ctx.m_loc.file_name(), ctx.m_cond_str, diag_msg);
            else
                std::println("{} | {}:{} | {} | {}", DIAG_STR[std::to_underlying(ctx.m_type)], ctx.m_loc.file_name(), ctx.m_loc.line(), ctx.m_cond_str,
                             std::string_view{g_log_buffer, out.m_cur});
        } else {
            if (g_diag_handler)
                (*g_diag_handler)(g_diag_handler_data, ctx.m_type, ctx.m_level, ctx.m_loc.line(), ctx.m_loc.file_name(), {}, diag_msg);
            else
                std::println("{} | {}", DIAG_STR[std::to_underlying(ctx.m_type)], std::string_view{g_log_buffer, out.m_cur});
        }
    }

    void logDiagnostic(DiagnosticCtx const& ctx) {
        if (g_diag_handler)
            (*g_diag_handler)(g_diag_handler_data, ctx.m_type, ctx.m_level, ctx.m_loc.line(), ctx.m_loc.file_name(), ctx.m_cond_str, {});
        else
            std::println("{} | {}:{} | {}", DIAG_STR[std::to_underlying(ctx.m_type)], ctx.m_loc.file_name(), ctx.m_loc.line(), ctx.m_cond_str);
    }

} // namespace details
} // namespace slk

#else

namespace slk {

void setDiagnosticHandler(DiagnosticHandler, void*) {}

}


#endif
