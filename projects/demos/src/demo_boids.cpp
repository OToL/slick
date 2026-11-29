#include "demo_boids.hpp"

#include <slk/math/utils.hpp>
#include <slk/math/constants.hpp>
#include <slk/math/vector3.hpp>
#include <slk/math/aabb2.hpp>
#include <slk/color.hpp>

#include <bgfx_utils/imgui/imgui.h>
#include <bgfx_utils/conversion.h>
#include <bgfx_utils/debugdraw/debugdraw.h>

import std;

namespace {
struct Boid {
    slk::Vector3f m_pos;
    slk::Vector3f m_velocity;
};

struct FleetParams {
    slk::u32 m_boid_cnt = 150;
    slk::f32 m_protection_range = 1.f;
    slk::f32 m_visual_range = 10.f;
    slk::f32 m_init_spawn_range = 10.f;
    slk::f32 m_init_spanw_safe_dist2 = .6f * .6f;
    slk::f32 m_turn_speed = 3.f;
    slk::f32 m_avoid_factor = 1.f;
    slk::f32 m_matching_factor = 1.f;
    slk::f32 m_cohesion_factor = 0.8f;
    slk::Vector2f m_speed_range{5.f, 8.f};
    slk::AABB2f m_bounding_volume{{-20.f, -20.f}, {20.f, 20.f}};
};

struct DemoState {
    FleetParams m_fleet_params;
    std::vector<Boid> m_boids;
};

void initBoids(DemoState& state) {
    FleetParams const& params = state.m_fleet_params;
    state.m_boids.resize(state.m_fleet_params.m_boid_cnt);

    std::mt19937 gen(42);
    std::uniform_real_distribution<slk::f32> spawn_dist(0.f, 1.f);
    std::uniform_real_distribution<slk::f32> spawn_angle(0.f, 2.f * slk::PI_F32);
    std::uniform_real_distribution<slk::f32> spawn_dir(0.f, 2.f * slk::PI_F32);
    std::uniform_real_distribution<slk::f32> spawn_vel(params.m_speed_range.m_x, params.m_speed_range.m_y);
    slk::u32 constexpr PLACEMENT_TRY_CNT = 5;

    size_t processed_cnt = 0;
    for (Boid& boid : state.m_boids) {
        slk::u32 try_cnt = 0;
        slk::b8 is_valid_spawn = false;

        while ((try_cnt < PLACEMENT_TRY_CNT) && !is_valid_spawn) {
            const slk::f32 pos_angle = spawn_angle(gen);
            const slk::f32 pos_dist = std::sqrt(spawn_dist(gen)) * params.m_init_spawn_range;

            boid.m_pos = slk::Vector3f{std::cos(pos_angle), 0.f, std::sin(pos_angle)} * pos_dist;
            boid.m_pos.m_y = 1.f;

            is_valid_spawn = true;
            for (size_t prev_idx = 0; is_valid_spawn && (prev_idx < processed_cnt); ++prev_idx) {
                auto const& prev_boid = state.m_boids[prev_idx];

                slk::f32 const boids_sqr_dist = (boid.m_pos - prev_boid.m_pos).length2();
                is_valid_spawn = boids_sqr_dist > params.m_init_spanw_safe_dist2;
            }

            ++try_cnt;
        }
        // assert(is_valid_spawn);

        const slk::f32 dir_angle = spawn_dir(gen);
        boid.m_velocity = slk::Vector3f{std::cos(dir_angle), 0.f, std::sin(dir_angle)} * spawn_vel(gen);

        ++processed_cnt;
    }
}

slk::b8 init(DemoHdl& hdl) {
    DemoState* const state = new DemoState{};
    hdl = state;

    initBoids(*state);

    return true;
}

slk::b8 shutdown(DemoHdl hdl) {
    delete static_cast<DemoState*>(hdl);

    return true;
}

slk::b8 update(DemoHdl hdl, slk::f32 frame_delta_ms, slk::Camera& /* cam */) {
    DemoState& state = *static_cast<DemoState*>(hdl);
    FleetParams const& params = state.m_fleet_params;
    slk::f32 const delta_sec = frame_delta_ms / 1000.f;

    auto const prev_boids = state.m_boids;

    size_t curr_boid_idx = 0;
    for (Boid const& boid : prev_boids) {
        slk::Vector2f const pos2d{boid.m_pos.m_x, boid.m_pos.m_z};
        slk::Vector3f close_delta{};
        slk::Vector3f visible_velocity_avg{};
        slk::Vector3f visible_pos_avg{};
        slk::u32 visible_boid_cnt = 0;

        for (size_t idx = 0; idx != state.m_boids.size(); ++idx) {
            if (idx != curr_boid_idx) {
                Boid const& other_boid = prev_boids[idx];
                auto const delta = boid.m_pos - other_boid.m_pos;

                if (delta.length2() <= params.m_visual_range * params.m_visual_range) {
                    if (delta.length2() <= params.m_protection_range * params.m_protection_range) {
                        close_delta += delta;
                    } 
                    else {
                        ++visible_boid_cnt;
                        visible_velocity_avg += other_boid.m_velocity;
                        visible_pos_avg += other_boid.m_pos;
                    }
                }
            }
        }

        auto& out_boid = state.m_boids[curr_boid_idx];

        out_boid.m_velocity += close_delta * params.m_avoid_factor * delta_sec;

        if (visible_boid_cnt) {
            out_boid.m_velocity += (visible_velocity_avg / visible_boid_cnt - out_boid.m_velocity) * params.m_matching_factor * delta_sec;
            out_boid.m_velocity += (visible_pos_avg / visible_boid_cnt - out_boid.m_pos) * params.m_cohesion_factor * delta_sec;
        }

        // Steering in valid space
        if (!params.m_bounding_volume.contains(pos2d)) {
            if (pos2d.m_x > params.m_bounding_volume.m_max.m_x) {
                out_boid.m_velocity -= slk::Vector3f{params.m_turn_speed * delta_sec, 0, 0};
            }
            if (pos2d.m_y > params.m_bounding_volume.m_max.m_y) {
                out_boid.m_velocity -= slk::Vector3f{0, 0, params.m_turn_speed * delta_sec};
            }
            if (pos2d.m_x < params.m_bounding_volume.m_min.m_x) {
                out_boid.m_velocity += slk::Vector3f{params.m_turn_speed * delta_sec, 0, 0};
            }
            if (pos2d.m_y < params.m_bounding_volume.m_min.m_y) {
                out_boid.m_velocity += slk::Vector3f{0, 0, params.m_turn_speed * delta_sec};
            }
        }

        // clamp velocity
        slk::f32 const speed = out_boid.m_velocity.length();
        if (slk::nearZero(speed)) {
            out_boid.m_velocity = boid.m_velocity.normalized() * params.m_speed_range.m_x;
        } else if (speed < params.m_speed_range.m_x) {
            out_boid.m_velocity = out_boid.m_velocity.normalized() * params.m_speed_range.m_x;
        } else if (speed > params.m_speed_range.m_y) {
            out_boid.m_velocity = out_boid.m_velocity.normalized() * params.m_speed_range.m_y;
        }

        out_boid.m_pos += out_boid.m_velocity * delta_sec;

        ++curr_boid_idx;
    }

    return true;
}

void draw3d(DemoHdl hdl, slk::f32 /* frame_delta_ms */, slk::Camera const& /* cam */) {
    DemoState const& state = *static_cast<DemoState*>(hdl);
    FleetParams const& params = state.m_fleet_params;

    DebugDrawEncoder dde;
    dde.begin(0);

    dde.push();
    dde.setColor(slk::ColorU32::GREEN().abgr());
    dde.setWireframe(true);

    dde.draw(bx::Aabb{.min = bx::Vec3{params.m_bounding_volume.m_min.m_x, 0.f, params.m_bounding_volume.m_min.m_y},
                      .max = bx::Vec3{params.m_bounding_volume.m_max.m_x, 2.f, params.m_bounding_volume.m_max.m_y}});

    dde.pop();

    for (Boid const& boid : state.m_boids) {
        if (params.m_bounding_volume.contains(slk::Vector2f{boid.m_pos.m_x, boid.m_pos.m_z})) {
            dde.setColor(slk::ColorU32::GREEN().abgr());
        } else {
            dde.setColor(slk::ColorU32::RED().abgr());
        }

        slk::Vector3f boid_end = boid.m_pos + boid.m_velocity.normalized();
        dde.draw(bx::Cone{.pos = bgfx_utils::toBxVec3(boid.m_pos), .end = bgfx_utils::toBxVec3(boid_end), .radius = 0.2f});
        // dde.draw(bx::Cone{.pos = bgfx_utils::toBxVec3(boid.m_pos), .end = bgfx_utils::toBxVec3(boid_end), .radius = 0.2f});
    }

    dde.end();
}

void draw2d(DemoHdl /* hdl */, slk::f32 /* frame_delta_ms */) { }

void drawImgui(DemoHdl hdl, slk::f32 /* frame_delta_ms */) {
    DemoState& state = *static_cast<DemoState*>(hdl);
    FleetParams& params = state.m_fleet_params;

    if (ImGui::Button("Reset")) {
        initBoids(state);
    }

    ImGui::InputScalar("Init boid count", ImGuiDataType_U32, &params.m_boid_cnt);
    ImGui::InputFloat("Init spawn range", &params.m_init_spawn_range, 0.5f, 1.0f, "%.2f");
    ImGui::InputFloat("Protection range", &params.m_protection_range, 0.5f, 1.0f, "%.2f");
    ImGui::InputFloat("Visual range", &params.m_visual_range, 0.5f, 1.0f, "%.2f");
    ImGui::InputFloat("Turn speed", &params.m_turn_speed, 0.5f, 1.0f, "%.2f");
    ImGui::InputFloat("Avoid factor", &params.m_avoid_factor, 0.01f, 0.1f, "%.2f");
    ImGui::InputFloat("Matching factor", &params.m_matching_factor, 0.01f, 0.1f, "%.2f");
    ImGui::InputFloat("Cohesion factor", &params.m_cohesion_factor, 0.001f, 0.01f, "%.3f");
    ImGui::InputFloat2("Speed range", params.m_speed_range.data(), "%.2f");

    ImGui::TextUnformatted("Bounding volume");
    ImGui::InputFloat2("Min", params.m_bounding_volume.m_min.data(), "%.2f");
    ImGui::InputFloat2("Max", params.m_bounding_volume.m_max.data(), "%.2f");
}
} // namespace

DemoDesc boidsDemo() {
    return {.m_id = BOIDS_DEMO_ID,
            .m_info = DemoInfo{.m_name = "Boids demo", .m_descriptionm = "Boids demo", .m_caps = EDemoCapBits::DEBUG_IMGUI},
            .m_api = {
                .m_init = &init, .m_shutdown = &shutdown, .m_update = &update, .m_drawImgui = &drawImgui, .m_draw3d = &draw3d, .m_draw2d = &draw2d}};
}
