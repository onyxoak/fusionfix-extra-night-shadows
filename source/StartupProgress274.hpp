#pragma once
#include <atomic>
namespace startup_progress274 {
// Initialization-only numeric witness. No file IO or callback polling.
enum class Stage {
 Unknown,Routing,Configuration,Logging,ImageRead,ImageParse,FrameBoundary,
 PauseBindings,WaitUnpack,BackendDiscovery,NormalizeHooks,Volumetric,
 BackendHooks,PoleHooks,LightPreparation,NativeGuards,GameBindings,
 CoreHooks,ModelHooks,GeometryHooks,ShutdownHooks,ProjectionHooks,
 ConsumerHooks,HookLayout,DiagnosticHooks,EnableCore,EnableLighting,
 NightSettings,GraphicsMenu,Active
};
inline std::atomic<Stage> current{Stage::Unknown};
inline void Set(Stage stage) noexcept {current.store(stage,std::memory_order_relaxed);}
inline const char* Name(Stage stage) noexcept {
 switch(stage){
 case Stage::Routing:return "routing";
 case Stage::Configuration:return "configuration";
 case Stage::Logging:return "support_log";
 case Stage::ImageRead:return "game_image_read";
 case Stage::ImageParse:return "game_image_parse";
 case Stage::FrameBoundary:return "frame_boundary_lookup";
 case Stage::PauseBindings:return "pause_bindings";
 case Stage::WaitUnpack:return "wait_unpacked_frame";
 case Stage::BackendDiscovery:return "shadow_backend_discovery";
 case Stage::NormalizeHooks:return "installed_hook_normalization";
 case Stage::Volumetric:return "volumetric_integration";
 case Stage::BackendHooks:return "shadow_backend_hooks";
 case Stage::PoleHooks:return "lamp_shadow_hooks";
 case Stage::LightPreparation:return "lighting_producers";
 case Stage::NativeGuards:return "native_shadow_instructions";
 case Stage::GameBindings:return "native_game_bindings";
 case Stage::CoreHooks:return "core_hook_preparation";
 case Stage::ModelHooks:return "model_light_hooks";
 case Stage::GeometryHooks:return "geometry_hooks";
 case Stage::ShutdownHooks:return "shutdown_resource_hooks";
 case Stage::ProjectionHooks:return "model_projection_hooks";
 case Stage::ConsumerHooks:return "shadow_consumer_hooks";
 case Stage::HookLayout:return "hook_range_layout";
 case Stage::DiagnosticHooks:return "optional_profiling_hooks";
 case Stage::EnableCore:return "enable_core_hooks";
 case Stage::EnableLighting:return "enable_lighting_hooks";
 case Stage::NightSettings:return "native_night_settings";
 case Stage::GraphicsMenu:return "graphics_menu";
 case Stage::Active:return "active";
 default:return "unknown";
 }
}
}
