#pragma once

#include "diagnostics.hpp"

namespace slk {

class InputApi;
class CoreApi;

struct ApiRegistry {
    InputApi* m_input = nullptr;
    CoreApi* m_core = nullptr;
};

// TApi declares a registry slot holding a TApi*
template <typename TApi>
concept RegistryApiType =  requires { TApi::API_SLOT; };

namespace details {
    // accessed directly (no function call) so api<T>() stays cheap in every build
    extern ApiRegistry g_api_registry;
}

template<RegistryApiType TApi>
TApi* tryApi() {
    return details::g_api_registry.*TApi::API_SLOT;
}

template<RegistryApiType TApi>
TApi& api() {

    ApiRegistry const& reg = details::g_api_registry;
    sb_assert(reg.*TApi::API_SLOT, "Api not registered");

    return *(reg.*TApi::API_SLOT);
}

template<RegistryApiType TApi>
TApi* registerApi(TApi* api_inst) {

    ApiRegistry& reg = details::g_api_registry;
    TApi* const prev_api = reg.*TApi::API_SLOT;

    reg.*TApi::API_SLOT = api_inst;

    return prev_api;
}

template<RegistryApiType TApi>
TApi* unregisterApi(TApi* api_inst) {
    if (sb_unexpected(tryApi<TApi>() != api_inst, "The unregistered Api is not the current one"))
    {
        return nullptr;
    }

    return registerApi<TApi>(nullptr);
}

}

#define sb_declare_api(name) \
    static constexpr auto API_SLOT = &slk::ApiRegistry::m_##name

