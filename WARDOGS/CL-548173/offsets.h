#pragma once
#include <cstdint>
#include <string>

// Wardogs is UE 5.7.4. Global RVAs and chain offsets below are the values
// collected from the public DMA/UEDumper research for the CL-516586 line.
// Re-resolve after a client update; config.ini overrides every field. The AOB
// signatures are still available for updates, but are off by default because
// the pinned CL-548173 RVAs are stable and scanning adds startup latency.
struct Offsets {
    // Global RVAs (fallback when AOB scanning fails).
    // Current live values (CL-548173); AOB is disabled by default for latency.
    uint64_t rva_gnames   = 0x0D17CD40;
    uint64_t rva_gobjects = 0x0D24F560;
    uint64_t rva_gworld   = 0x0D3DBD08;
    uint64_t rva_gengine  = 0x0D0CEC50;

    // UObject.
    uint64_t uobject_class = 0x10;
    uint64_t uobject_name  = 0x18;

    // World / game instance / local player.
    uint64_t world_game_instance         = 0x228;
    uint64_t game_instance_local_players = 0x38;
    uint64_t local_player_controller     = 0x30;
    uint64_t controller_camera_manager   = 0x370;
    // AController::ControlRotation (FRotator: three doubles). The camera cache
    // can retain a stale yaw; projection uses this live yaw when it is close.
    uint64_t controller_control_rotation = 0x330;
    // APlayerController::PlayerState (live in-match controller points at the
    // local PS_WDPlayerStateSession_C here).
    uint64_t controller_player_state     = 0x2C0;
    uint64_t controller_pawn             = 0x360;

    // Camera cache.
    uint64_t camera_cache = 0x1560;
    uint64_t camera_pov   = 0x10;
    // APlayerCameraManager::ViewTarget actor (its POV occupies the candidate
    // record at +0x10); used to distinguish a vehicle camera from on-foot aim.
    uint64_t camera_manager_view_target = 0x350;

    // Game state / player array.
    uint64_t world_game_state              = 0x1B0;
    uint64_t game_state_player_array       = 0x2D0;
    uint64_t game_state_player_array_count = 0x2D8;

    // PlayerState.
    uint64_t player_state_pawn             = 0x330;
    // PS_WDPlayerStateSession_C: +0x360 holds the replicated name for local and
    // remote entries (the old +0x350 name is populated for the local entry only).
    uint64_t player_state_name             = 0x360;
    uint64_t player_state_faction_component = 0x5F0;

    // Pawn.
    // Current live build (CL-548173): the body mesh is at +0x3A0 and its
    // ComponentToWorld translation is at the character's feet. The root/capsule
    // at +0x1C0 is the capsule centre, 96 cm above the feet.
    uint64_t pawn_mesh               = 0x3A0;
    // B_WDCore_MoverPlayerCharacter_C: WDCharacterVitalityComponent pointer.
    uint64_t pawn_vitality_component = 0x748;
    uint64_t pawn_bleedout           = 0x810;
    uint64_t pawn_player_state       = 0x2D8;
    uint64_t actor_root_component    = 0x1C0;

    // Component transform (LWC FTransform, translation is three doubles).
    uint64_t mesh_component_to_world = 0x210;
    uint64_t transform_translation   = 0x20;

    // Vitality component. +0x130/+0x134 are the replicated current/max health
    // read from remote PlayerStates; +0x174 is local-predicted and is 0 on
    // remote pawns (using it would mark every remote player as downed).
    uint64_t vitality_current = 0x130;
    uint64_t vitality_max     = 0x134;

    // Faction component -> faction data.
    // Current WDFactionComponent carries the faction tag FName at +0x110;
    // the old Faction/FactionData chain is kept only as a fallback.
    uint64_t faction_component_tag     = 0x110;
    uint64_t faction_component_faction = 0x128;
    uint64_t faction_data_team         = 0x108;

    // World levels / level actor container (for vehicle, loot, objective ESP).
    uint64_t world_persistent_level = 0x30;
    uint64_t world_levels           = 0x1C8;
    uint64_t level_actor_container  = 0xE0;
    uint64_t level_actors_array     = 0x28;
    uint64_t level_actors_count     = 0x30;

    // FNamePool layout. 0 = auto probe, 1 = stock UE5 variable-length,
    // 2 = Wardogs padded layout (8-byte slot, header at +8, data at +0xC).
    int name_pool_layout            = 2;
    // The current build's FNamePool object is at GNames; its blocks table
    // starts at +0x10 (verified against the block pointers in the live pool).
    uint64_t name_pool_blocks_offset = 0x10;
    int name_entry_stride           = 8;
    int name_header_offset          = 8;
    int name_data_offset            = 12;
    int name_fixed_kind             = 2;
    int name_fixed_len              = 22;

    // AOB scanning. Off by default: the pinned RVAs avoid a multi-second module
    // scan at startup. Turn it back on after a game update to re-locate globals.
    bool use_aob = false;
    std::string aob_gobjects_sig  = "3B 05 ? ? ? ? 7D 1E 8B C8 0F B7 C0 48 C1 E9 10 48 8D 14 40 48 8B 05 ? ? ? ? 48 8B 0C C8 48 8D 04 D1";
    uint64_t aob_gobjects_disp    = 0x18;
    std::string aob_gnames_sig    = "48 8D 0D ? ? ? ? 0F 10 00 0F 11 44 24 40";
    uint64_t aob_gnames_disp      = 0x3;
    std::string aob_gworld_sig    = "48 8B 41 18 48 85 C0 74 09 48 8B 40 30 48 85 C0 75 07 48 8B 05 ? ? ? ?";
    uint64_t aob_gworld_disp      = 0x15;
    std::string aob_gengine_sig   = "48 8B 05 ? ? ? ? 48 85 C0 0F 84 ? ? ? ? 48 39 98 88 0C 00 00";
    uint64_t aob_gengine_disp     = 0x3;
};

// Candidate lists used by runtime probes.  The reader seeds entry [0] from
// the configured Offsets values at startup, so config.ini can retarget a
// hotfix without a rebuild while the remaining entries stay as fallbacks.
inline uint64_t kMeshCandidates[]                = {0x3A0, 0xC78, 0xC80, 0x390};
inline uint64_t kComponentToWorldCandidates[]    = {0x210, 0x1D0, 0x1E0};
inline uint64_t kCameraCacheCandidates[]         = {0x350, 0xC40, 0x1560, 0x1E40};
inline uint64_t kControllerPawnCandidates[]      = {0x360, 0x2F8, 0x308};
