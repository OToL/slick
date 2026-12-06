#pragma once

#include "base.hpp"
#include "api.hpp"
#include "diagnostics.hpp"
#include "math/rand.hpp"

namespace slk {

enum class EDiagnostic : u8;

class CoreApi {

public:

    sb_declare_api(core);

    struct DiagnosticParams {
        DiagnosticHandler m_handler = nullptr;
        void* m_handler_user_data = nullptr;
        u8 m_max_level = DIAGNOSTIC_LEVEL_DEFAULT;
    };

    struct Params {
        RandSeed m_rand_seed;
        DiagnosticParams m_diagnostics;
    };

    CoreApi() = default;

    CoreApi& operator = (CoreApi const&) = delete;
    CoreApi(CoreApi const&) = delete;

    b8 initialize(Params const& params); 
    b8 shutdown();
    void update();

    // convenience RNG for non-critical randomness; use a dedicated RandGen instance where reproducibility matters
    RandGen& rand() {return m_rand;}

private:

    b8 m_initilized = false;
    RandGen m_rand;
};

inline CoreApi& coreApi() {return api<CoreApi>();}

}
