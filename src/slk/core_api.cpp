#include "core_api.hpp"

namespace slk {

b8 CoreApi::initialize(Params const& params) {

    if (sb_unexpected(m_initilized, "CoreApi is already initialized"))
        return false;

    m_rand.reset(params.m_rand_seed);
    setDiagnosticHandler(params.m_diagnostics.m_handler, params.m_diagnostics.m_handler_user_data);
    g_max_diagnostic_level = params.m_diagnostics.m_max_level;

    m_initilized = true;

    return true;
}

b8 CoreApi::shutdown() {

    if (sb_unexpected(!m_initilized, "CoreApi is not initialized"))
        return false;

    m_initilized = false;

    setDiagnosticHandler(nullptr, nullptr);

    return true;
}

void CoreApi::update() {

}

}
