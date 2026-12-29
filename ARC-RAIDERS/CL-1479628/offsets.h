// language: C++, file: offsets.h, target: Windows 10/11 x64, MSVC
// ARC Raiders offset pack for CL-1479628 (19 Dec 2026).
// The object token XOR, vtable ids and field offsets were derived from the live
// build; everything is overridable in offsets.ini so a patch needs no recompile.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct Offsets {
    // ---- live root and protected-pointer token key ----
    // Module global holding UEmbarkLocalPlayer* (survives map travel).
    uint64_t static_local_player = 0xF99BB10;
    // qword at obj+0x20/+0x40/+0x60/+0x80, XOR this key -> Class / Outer / FName.
    uint64_t token_xor = 0xDD5591F5F36C6A1Full;

    // ---- class vtables used to validate decoded outer pointers ----
    uint64_t level_vtable = 0x14C78E4D0;
    uint64_t world_vtable = 0x14CB60520;
    uint64_t player_character_vtable = 0x14D578430;
    uint64_t camera_manager_vtable = 0x14CACDDD0;
    // Hostile ARC machines (ANuConstructable actors). Disjoint from the human
    // APioneerPlayerCharacter vtable above.
    uint64_t arc_actor_vtable = 0x14D35B950;

    // ---- readable chain (Controller -> ULevel/UWorld via decoded Outer) ----
    uint64_t local_player_controller = 0xA0;
    uint64_t controller_player_state = 0x408;
    uint64_t controller_acknowledged_pawn = 0x428;
    uint64_t pawn_game_instance = 0x870;

    // Local PlayerCameraManager POV block: loc at +0x500, rot at +0x528, fov +0x550.
    uint64_t camera_cache_private = 0x4F0;
    uint64_t camera_pov = 0x10;
    uint64_t camera_rotation = 0x28;
    uint64_t camera_fov = 0x50;

    // ---- actors ----
    uint64_t level_actors = 0x110; // ULevel::Actors (TArray<AActor*>)
    bool auto_actors = true;

    // ---- pawn / components ----
    uint64_t pawn_player_state = 0x3F8;
    uint64_t actor_root_component = 0x258;
    uint64_t character_mesh = 0x458;
    uint64_t capsule_half_height = 0x690; // UCapsuleComponent: float (observed 92)
    uint64_t capsule_radius = 0x694;      // UCapsuleComponent: float (observed 34)
    // ARC machine root is a USkeletalMeshStyleComponent. Its transform sits at
    // +0x1110 (quat xyzw doubles, translation, then scale xyz), mesh pointer
    // at +0x6F0. Mesh asset ImportedBounds: origin/extent/radius doubles.
    uint64_t arc_mesh_component = 0x6F0;
    uint64_t arc_component_transform = 0x1110;
    uint64_t arc_scale_offset = 0x1150;
    uint64_t arc_mesh_bounds = 0x190;
    uint64_t scene_relative_location = 0x258;
    uint64_t scene_component_velocity = 0; // not resolved yet; 0 = skip

    // ---- player state ----
    uint64_t player_state_name = 0; // encrypted in this build; 0 = use generic label

    // ---- live health (UHealthComponent subobject on each character) ----
    uint64_t health_component = 0xD70;       // APioneerPlayerCharacter -> UHealthComponent*
    uint64_t health_current = 0x490;         // double, current health
    uint64_t health_max = 0x498;             // double, max health (100)

    // ---- optional experimental ----
    // 0 disables the read. When non-zero this is the offset from APlayerState to a
    // float HP value in 0..1 (or a 0..100 value when health_percent_scale==100).
    uint64_t player_state_health = 0;
    double health_percent_scale = 100.0;

    // Candidate actor offsets probed for a PlayerState* when pawn_player_state==0.
    std::vector<uint64_t> state_offsets() const {
        std::vector<uint64_t> v;
        if (pawn_player_state != 0) v.push_back(pawn_player_state);
        return v;
    }

    bool load(const std::string& path);
    bool write_default(const std::string& path) const;
};
