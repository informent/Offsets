# VALORANT 13.11 ("Ares-Core") offsets / fields research

Researched 2026-12-19 for Vanta. Read-only inspection + web research; no game launch, no driver use, no runtime memory reads.
Confidence labels: **High** = exact field exists in the 13.11 SDK dump at that offset; **Medium** = inferred from related fields/method names, needs a runtime probe; **Low** = hypothesis / availability unverified.

## 0. Bottom line

1. A full public **13.11** Ares-Core SDK dump exists: `hadevn/Valorant-SDK-2024`, commit **b9684ad61304117d6af56ecfe595d9425123514a**, 2026-12-02 18:34 UTC, folder `5.3.2-6022148+++Ares-Core+release-13.11-ShooterGame`. This is the primary source for this report. Its build number (6022148) matches the public 13.11 build id. Several Vanta-known offsets line up exactly with it (DamageHandler 0xC70, Inventory 0xC08, Mesh 0x4F0, PlayerState 0x488, CameraManager 0x528), so the dump is credible and internally consistent.
2. `iReignV/Valorant-Offsets` latest (commit 11a3900, 2026-12-02 19:20 UTC) is **only partly current**. GWorld 0xD6632A0 is new; DamageHandler 0xC70 and Inventory 0xC08 were updated in that commit. The shield, visibility, minimap-component and `CurrentEquippable` values in that file **do not match the 13.11 dump** (details below). They were carried over unchanged from older lists (the same values appear in a patch 12.05 list). Do not treat that file as one coherent 13.11 layout.
3. The claimed shield fields (`damage_handler+0x118/0x124/0x128`) are **not shield fields in 13.11**. At 0x118 is `OnPreDeath`, at 0x128 is `OnRespawn` (both 16-byte multicast delegates), and 0x124 falls inside the first delegate. The real health/shield storage visible in the dump is `UDamageableComponent::CachedLife[4]` at 0x200.
4. The claimed visibility path `AShooterCharacter+0x538 -> component -> +0x521` is **invalid in 13.11**. `+0x538` is inside `ACharacter::BasedMovement` (`FBasedMovementInfo.Location.Y`), not a component pointer. The current `UVisibilityComponent::CharactersWithVisibility` is a TArray at **0x108**; **0x118 is `EnemyVisibility`** (an enum byte). `bIsVisible`/`bLocalObserver` exist on `UShooterCharacterMinimapComponent` at **0x691 / 0x6D0**, not on the visibility component. No direct pointer to that minimap component from the character/player state was found in the dump.
5. Player names: `APlayerState::PlayerNamePrivate` is a plain **FString at 0x508** in 13.11; no encryption is indicated by the SDK. Riot's privacy feature can replace the displayed name with a generic name/agent name, so the value may not be the real Riot ID. `AAresPlayerStateBase::AuthMegapacketGameName` (0x6C0) / `AuthMegapacketTagLine` (0x6D0) are a second FString candidate.
6. Agent identity: no simple integer "agent id" field on the current character/player state was found. Candidates: `AShooterCharacter::DataAsset` (weak pointer to `UCharacterDataAsset`, 0x13D8; DeveloperName/ShippingName FNames in the asset), `AShooterPlayerState::DesiredClass` (FGuid 0xBE8), and a very interesting but likely debug/replay-only snapshot struct carrying `AgentName`, health, shield, ammo and location.

## 1. Sources (exact URLs / dates)

| Source | Pin / date | Notes |
|---|---|---|
| [hadevn/Valorant-SDK-2024 13.11 dump](https://github.com/hadevn/Valorant-SDK-2024/tree/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK) | commit `b9684ad61304117d6af56ecfe595d9425123514a`, authored 2026-12-02T18:34:06Z, message "Release NEW SDK"; repo pushed 18:34:22Z | Dumper-7 output: `Basic.hpp`, `ShooterGame_classes.hpp`, `ShooterGame_structs.hpp`, `ShooterGame_functions.cpp`, `Engine_classes.hpp`, etc. Downloaded and searched locally. |
| [iReignV/Valorant-Offsets/Offsets](https://github.com/iReignV/Valorant-Offsets/blob/11a390027bf9e8c0656bf87004c79eace08ccc66/Offsets) | commit `11a390027bf9e8c0656bf87004c79eace08ccc66`, 2026-12-02T19:20:00Z, "Update Offsets" | raw text; 13.11 GWorld 0xD6632A0 but mixed stale fields. |
| [iReignV compare 2026-10-11..2026-12-02](https://github.com/iReignV/Valorant-Offsets/compare/6d0545080d4725559bcea6980c497d7ebff62c94...11a390027bf9e8c0656bf87004c79eace08ccc66) | shows only 3 changed lines in that span | GWORLD 0xD35FE30->0xD6632A0, inventory 0xBF8->0xC08, damage_handler 0xC58->0xC70. Everything else unchanged, including the stale visibility/shield/equippable/minimap values. |
| [Patch 12.05 offset document (Scribd 1025093943)](https://www.scribd.com/document/1025093943/1) | uploaded by `laptemailuses`; document says "patch 12.05" | contains the exact same `shieldtype=0x118, shieldlife=0x124, shieldmaxlife=0x128`, `VisibilityComponent=0x538`, `CharactersWithVisibility=0x118`, `bIsVisible=0x521`, `bLocalObserver=0x550`, `CurrentEquippable=0x278` values. Strong proof iReignV copied/carried old values. |
| [love4yr6/valorant-cheat (AtomGit/GitCode)](https://gitcode.com/love4yr6/valorant-cheat) | commit `8c909a10399bdb7471e3bd06949dfdd333cb9d87`, 2026-09-27 | 13.06 China Ares-Core SDK consumer. Its README says GWorld 0xD489DD8, CameraCache 0x17B0, AcknowledgedPawn 0x518; not 13.11. Only useful for methodology (FName/AppendString, matrix projection). |
| [Overwolf GEP VALORANT docs](https://dev.overwolf.com/ow-native/live-game-data-gep/supported-games/valorant/) | live docs fetched 2026-12-19 | Internal agent codename -> real agent mapping; confirms privacy feature may replace names with agent names. |
| [VALORANT Wiki: Armor and Shield](https://wiki.playvalorant.com/en-us/Armor_and_Shield) | last edited 2026-07-26 | Light Armor absorbs up to 25; Heavy Armor up to 50; Regen Shield 25 current with a 50 regeneration pool. |
| [Riot Support: Anonymizing Your Riot ID](https://support.riotgames.com/en-us/riot/account/anonymizing-your-riot-id) | post dated 2026-02-10 | Players can hide Riot ID / use generic names for players outside their party. |

SDK line links below use the pinned commit `b9684ad...`. Decode `%2B` as `+` in the folder name.

## 2. Shield / health fields

### What the 13.11 dump actually says

`AShooterCharacter::DamageHandler` = **0xC70**, type `UDamageableComponent*` ([ShooterGame_classes.hpp:109730](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L109730)). `UDamageableComponent` starts at [line 19428](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L19428). Its fields:

| Offset | Field | Type | Comment |
|---|---|---|---|
| 0x118 | `OnPreDeath` | `TMulticastInlineDelegate<void(const UDamageResponse*)>` (0x10) | **this is not shieldtype** |
| 0x124 | inside `OnPreDeath` delegate storage | — | **not shieldlife** |
| 0x128 | `OnRespawn` | `TMulticastInlineDelegate<void()>` (0x10) | **not shieldmaxlife** |
| 0x1E8 | `DamageSections` | `TArray<UDamageSectionComponent*>` | |
| 0x1F8 | `bCanDie` | bool | |
| 0x1F9 | `bAlive` | bool | useful alive check |
| 0x1FA | `CachedLifeValid[4]` | uint8[4] | per-entry validity flags |
| 0x200 | `CachedLife[4]` | `FHealthValue[4]`, 8 bytes each | **real cached health/shield values live here** |
| 0x230 | `InitialDamageSections` | TArray | |
| 0x348 | `DefaultMaxTotalHealth` | float | |

`FHealthValue` is exactly two floats: `Life` at +0x00, `MaximumLife` at +0x04 ([ShooterGame_structs.hpp:30685](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_structs.hpp#L30685)). Therefore, relative to `DamageHandler`:

- 0x200 / 0x204 = `CachedLife[0].Life` / `.MaximumLife` (floats) — exactly the project's known-working Health/MaxHealth.
- 0x208 / 0x20C = `CachedLife[1].Life` / `.MaximumLife`
- 0x210 / 0x214 = `CachedLife[2].Life` / `.MaximumLife`
- 0x218 / 0x21C = `CachedLife[3].Life` / `.MaximumLife`

The dump does not state which index is shield. **Hypothesis (Medium-Low):** index 0 = health, index 1 = shield, index 2 = overshield, index 3 = another layer. The health pair at index 0 is confirmed by Vanta's working 0x200/0x204 reads. Do not ship 0x208 as shield without probing. Probe: read all 8 floats plus `CachedLifeValid[0..3]`; observe which pair changes from 0/25/50 when armor is bought/damaged, and compare with the in-game HUD. `GetRawHealth()` and `GetRawShield()` exist on `UDamageableComponent` ([methods at lines 19493-19495](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L19493-L19495)), but no per-index accessor names reveal the mapping.

Other real shield-related fields (all High confidence as dump fields, semantics inferred from names):

| Owner | Offset | Field | Type |
|---|---|---|---|
| `AShooterCharacter` | 0x1120 | `MaxShield` | float ([line 109843](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L109843)) |
| `AShooterCharacter` | 0x1124 | `MaxOvershield` | float |
| `AShooterCharacter` | 0x1128 | `ShieldDegenerationPerSecond` | float |
| `FShooterSnapshotPlayer` | 0xA4 | `ShieldPoints` | int32 ([structs:34124](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_structs.hpp#L34124)) |
| `FShooterSnapshotPlayer` | 0xA8 | `ShieldRegen` | int32 |
| `FShooterSnapshotPlayer` | 0xAC | `ShieldType` | `EShooterSnapshotShieldType` (uint8) |

`EShooterSnapshotShieldType` in 13.11: `None=0, LightArmor=1, PlasmaArmor=2, HeavyArmor=3` (found just above the enum at structs line ~12995). This is the only current shield-type enum found. `PlasmaArmor` likely corresponds to the regenerating shield. There is **no `ShieldType`/`ShieldLife`/`ShieldMaxLife` UPROPERTY anywhere in the 13.11 ShooterGame class dump**; those names only occur in the snapshot struct and enum.

Plausible runtime totals: Light Armor 0-25, Heavy Armor 0-50, Regen Shield currently 0-25 with a 50-point regen pool (wiki). So a live "shield" float will normally be in **[0, 50]**; 100+ would indicate you are reading the wrong slot. Do not map any value as `ShieldMaxLife` from the old offsets.

Bottom line for Q1: `damage_handler` is a `UDamageableComponent`; old `shieldtype=0x118 / shieldlife=0x124 / shieldmaxlife=0x128` are not valid 13.11 fields (they point into delegates). Correct live storage is most likely `CachedLife[1]` (needs runtime index confirmation); `MaxShield`/`MaxOvershield` at character+0x1120/0x1124 are real floats but look like configured maxima, not current shield.

## 3. Display names and agent identity

### 3.1 Display names

- `APlayerState::PlayerNamePrivate` at **0x508**, type `FString` (16 bytes) ([Engine_classes.hpp:17338](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/Engine_classes.hpp#L17338)). Standard UE FString layout: data pointer at +0x00, Num (int32 chars) at +0x08, Max at +0x0C. Read Num*2 bytes as UTF-16LE. Getter in class: `GetPlayerName()`; `OnRep_PlayerName()` suggests replicated. **This is the primary name source (High for layout; not runtime-tested by me).**
- `AAresPlayerStateBase::AuthMegapacketGameName` at **0x6C0** and `AuthMegapacketTagLine` at **0x6D0**, both `FString` ([ShooterGame_classes.hpp:34617](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L34617), :34618). Looks like Riot ID game name + tagline from the auth megapacket; could be a fallback or real-name source when the display name is anonymized. Whether remote clients have these strings populated is not verified (Medium-Low).
- `AShooterPlayerState::bUseAgentNameAsPlayerName` at **0xBFA** (`bool`, Net) ([line 82856](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L82856)). If true, the name shown is the agent name (probably bots/anonymized players). Useful to decide label.
- `AAresPlayerStateBase::OnPlayerNameChanged` delegate at 0x658 (name updates exist); the game also has `GetAnonymizedNameOverride()` / `UpdateAnonymizedDisplayNameBaseOnCharacter()` methods in `AShooterPlayerState`, so names can legitimately be replaced/anonymized.
- No encryption field or encrypted-name method was found in the class dump. Riot's Jan/Feb 2026 privacy option lets players hide their Riot ID (generic name or agent name shown to players outside their party) — so an "odd" name may be by design, not a decryption failure. Cite Riot support / Overwolf docs above.

Suggested reading logic (code change for lead, not applied): read `PlayerState+0x508` FString with guards: `num` in 1..64, `ptr` plausible/non-null, `max >= num`, then read `num*2` bytes; require `IsWellFormedUtf16` and sanitized printable. If empty/invalid, try `+0x6C0`/`+0x6D0` and format `name#tag`; if still empty, fall back to agent name when bUseAgentNameAsPlayerName is set, else "Enemy". Do not read unbounded FString lengths.

Secondary name-related structures checked: `AOwnerExclusivePlayerInfo::AllPlayersObfuscatedPlayerInformation` at 0x570 is a TArray of `FObfuscatedPlayerInformation` that contains only `FUniqueNetIdRepl SubjectUniqueId` (0x30), `bIsAFK`, `ConnectionStatus` — **no name**. It is not a name source.

### 3.2 Agent identity

No small "agent ID" int was found on current `AShooterCharacter`/`AShooterPlayerState`. Ranked candidates:

1. **`AShooterCharacter::DataAsset` at 0x13D8, `TWeakObjectPtr<UCharacterDataAsset>`** ([line 109904](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L109904)). The dump marks it Protected, IsPlainOldData, UObjectWrapper; getter `GetDataAsset()`. It is a weak pointer (not a raw pointer) — in UE5 `FWeakObjectPtr` is {int32 ObjectIndex; int32 ObjectSerialNumber}; resolving needs GObjects. The asset type `UCharacterDataAsset` ([line 23430](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L23430)) has **`DeveloperName` FName at 0x1B0** and **`ShippingName` FName at 0x1BC** ([lines 23443-23444](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L23443)). Those are agent keys (e.g. Phoenix, Wraith) / shipping names. This is the cleanest "real" path if weak-pointer resolution or a different hard pointer to the data asset can be implemented. Confidence High for the field layout, Medium for practical use until the weak pointer is resolved.
2. **`AShooterPlayerState::DesiredClass` FGuid at 0xBE8** ([line 82853](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L82853)), plus methods `TryGetDesiredClassDataAsset()` and `GetDesiredClassDeveloperName()`. FGuid→agent mapping not established. `AShooterPlayerState::PossessedCharacter` 0xBC0 / `SpawnedCharacter` 0xBB8 ([82845-82846](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L82845)) give you the pawn pointer from the state.
3. **Icons:** `AShooterPlayerState::PlayerIconsComponent` at 0x8B8; `UPlayerIconsComponent::IconsOverride` (`FPlayerIcons`, 0x18) at +0xE8; `bHasIconsOverride` at +0x100. `FPlayerIcons` = {UTexture* DisplayIcon, UTexture* KillfeedIcon, UTexture* MinimapIcon} at +0/+8/+0x10. Only an optional override; **not an agent ID**. If present, texture identity could be hashed/mapped to an agent offline (Low). `UPlayerIconsComponent` fields at [ShooterGame_classes.hpp:99722](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L99722).
4. **Debug snapshot path (promising, availability unverified):** `UWorldStateSnapshotDebugComponent::DebugWorldStateSnapshotStruct` at component+0xE0, a replicated (`Net`) `FShooterWorldStateSnapshot` ([ShooterGame_classes.hpp:118139](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L118139)). Layout:
   - `FShooterWorldStateSnapshot`: PhaseTimeLeft float 0x10; bHasWinner bool 0x14; RoundID int32 0x18; RoundPhase enum 0x1C; WorldObjects 0x20; **Teams TArray<FShooterSnapshotTeam> 0x40**; PlayerInputs 0x50 ([structs:34263](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_structs.hpp#L34263)).
   - `FShooterSnapshotTeam`: TeamNumber 0x10; TeamRole 0x14; **Players TArray 0x18** (element size 0x1C8); AlivePlayers TArray 0x28.
   - `FShooterSnapshotPlayer` ([structs:34116](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_structs.hpp#L34116)): PlayerId 0x10; **AgentName `EShooterSnapshotAgentName` (uint8) 0x14**; MoveSnapshot 0x18 (FShooterSnapshotMove: Location 0x10, Rotation 0x28, Velocity 0x40, ControlRotation 0x58 → as player-relative offsets: Location 0x28, Rotation 0x40, Velocity 0x58, ControlRotation 0x70); HealthPoints int32 0xA0; ShieldPoints int32 0xA4; ShieldRegen 0xA8; ShieldType 0xAC; AmmoInMag 0xB0; AmmoReserves 0xB4; bIsReloading 0xB8; Kills 0xBC; Deaths 0xC0; Assists 0xC4; MovementMode 0xC8; Stance 0xC9; FOVDegrees 0xCC; VisibleEnemies TArray 0xE0; VisibleAllies 0xF0; MinimapEnemies 0x100; VisibleEnemyOutlines 0x110; TimeSinceLastSeenEnemies 0x150.
   - `EShooterSnapshotAgentName` values 1..30 (from dump): 1 Sarge, 2 Phoenix, 3 Thorne, 4 Hunter, 5 Pandemic, 6 Gumshoe, 7 Vampire, 9 Killjoy, 10 Breach, 11 Wraith, 12 Wushu, 13 Clay, 14 Guide, 15 Stealth, 16 Rift, 17 Grenadier, 18 Deadeye, 19 Sprinter, 20 BountyHunter, 21 Mage, 22 AggroBot, 23 Cable, 24 Sequoia, 25 Smonk, 26 Nox, 27 Cashew, 28 Terra, 29 Pine, 30 Iris (8 absent; 0 Unknown).
   - Overwolf docs map these codenames: Sarge=Brimstone, Phoenix=Phoenix, Thorne=Sage, Hunter=Sova, Pandemic=Viper, Gumshoe=Cypher, Vampire=Reyna, Killjoy=Killjoy, Breach=Breach, Wraith=Omen, Wushu=Jett, Clay=Raze, Guide=Skye, Stealth=Yoru, Rift=Astra, Grenadier=KAY/O, Deadeye=Chamber, Sprinter=Neon, BountyHunter=Fade, Mage=Harbor, AggroBot=Gekko, Cable=Deadlock, Sequoia=Iso, Smonk=Clove, Nox=Vyse, Cashew=Tejo, Terra=Waylay. Pine (29) and Iris (30) are newer and not in that docs mapping.
   - **Caveat:** the class name is `WorldStateSnapshotDebugComponent` and there are only a couple of Net `Debug...` fields; no field of that component type is referenced by any other class in the dump. It may only exist in replay/debug/AI modes, not normal live matches. No runtime evidence it is populated. Treat as a lead to probe (e.g. check whether the component exists on GameState/PlayerController/PlayerState), not a drop-in.

Bottom line for Q2: Name reading is straightforward from `APlayerState+0x508` FString; expect anonymized/generic names sometimes. Agent has no simple verified ID field; either resolve the weak `UCharacterDataAsset` at `AShooterCharacter+0x13D8` (then FNames at +0x1B0/+0x1BC), or use the snapshot `AgentName` enum if the debug component exists. `bUseAgentNameAsPlayerName` at 0xBFA is a cheap fallback indicator.

## 4. Visibility check — the stated path is wrong in 13.11

### Why `actor+0x538` cannot be a component pointer

In 13.11 `ACharacter` starts at 0x04F0 (Engine dump lines 21371+): Mesh 0x4F0, CharacterMovement 0x4F8, CapsuleComponent 0x500, AnimInstanceReplicationComponent 0x508, **BasedMovement at 0x510 (0x58 bytes)**, ReplicatedBasedMovement at 0x568... `AShooterCharacter` itself begins its own fields at 0x0888, so 0x538 is inherited `BasedMovement`. `FBasedMovementInfo` layout (Engine_structs.hpp:16728): BaseID 0x00, MovementBase 0x08, BoneName 0x10 (FName 0xC), Location 0x20 (FVector_NetQuantize100 0x18), Rotation 0x38 (0x18). Mapping:

| Expression | Actual location | What is read |
|---|---|---|
| `actor+0x538` | `BasedMovement+0x28` = `Location.Y` | a **float coordinate**, not a pointer |
| `actor+0x521` | `BasedMovement+0x11` = middle of `BoneName` FName | not bIsVisible |
| `actor+0x550` | `BasedMovement+0x40` = middle of `Rotation` | not bLocalObserver |

Any pointer validation (`plausible_ptr`, module-vtable check) should reject 0x538-derived values essentially always. So the reported path has **no chance** of working as written. High confidence (exact layout match in the 13.11 dump).

### Correct current UVisibilityComponent layout

`UVisibilityComponent` at [ShooterGame_classes.hpp:10926](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L10926) (class header: total size 0x190, 0xB8 own bytes after 0x00D8 base):

| Offset | Field | Type |
|---|---|---|
| 0x00E0 | `OnOwnerEnteredTeamSight` | delegate `<void(const AActor*, const TArray<AShooterCharacter*>& CharactersWithVisibility)>` |
| 0x00F0 | `OnOwnerExitedTeamSight` | delegate |
| 0x0100 | `bSeenByResult` | bool |
| **0x0108** | **`CharactersWithVisibility`** | `TArray<AShooterCharacter*>` (ptr/num/max 16 bytes) |
| **0x0118** | **`EnemyVisibility`** | `EEnemyVisibilityOption` uint8 (Always=0, Never=1, LineOfSight=2) |
| 0x0120 | `CanBeSeenByCharacterOverride` | delegate |
| 0x016C | `VisibilityLostTime` | float |
| 0x0170 | `ExitVisibilityTimerHandle` | FTimerHandle |

`UShooterCharacterVisibilityComponent` adds no fields. So even if you had a correct visibility-component pointer, the old `+0x118` would read the EnemyVisibility enum (plus padding), not the array; the array is at +0x108. The real component also has methods `CanBeSeenByCharacter`, `HasTeamSight`, `GetLastTimeVisibleToEnemy`, `HasAllianceSight`. Semantically this looks like team-sight/visibility bookkeeping (who has team sight on the owner), **not proven to be the same as the local camera's render LOS**; using it as "enemy is visible to me" would be an approximation at best. Confidence: layout High; "is this real ESP visibility" Medium at best.

### Where the old numbers may have come from / current equivalents

`UShooterCharacterMinimapComponent` ([line 110356](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L110356)):

| Offset | Field | Type |
|---|---|---|
| 0x0690 | `bHasBomb` | bool (spike carrier flag) |
| **0x0691** | **`bIsVisible`** | bool |
| 0x06B0 | `...` | (more fields) |
| **0x06B8** | **`VisibilityComponent`** | `UVisibilityComponent*` |
| **0x06D0** | **`bLocalObserver`** | bool |

So `bIsVisible=0x691`, `VisibilityComponent=0x6B8`, `bLocalObserver=0x6D0` are current **on the minimap component**, not on the character. Only two places reference this component type in the dump: `UBombMinimapComponent::HoldingBombComponents` (`TSet<UShooterCharacterMinimapComponent*>` at 0x6B0) and a TSubclassOf in `AAresPlayerController`. There is **no direct pointer field** from `AShooterCharacter` or `AShooterPlayerState` to it; a reader would need to enumerate actor components (or otherwise locate the minimap component) first. That has not been implemented/verified. The old list's `ShooterCharacterMinimapComponent=0x1218` / `CharacterPortraitMinimapComponent=0x1210` are not those pointers in 13.11: on `AShooterCharacter`, 0x1210 is `OnBecomeViewTarget` delegate and 0x1218 is inside it. (Also `bIsVisible`/`bLocalObserver` are not fields of UVisibilityComponent in 13.11; `UShooterCharacterMinimapComponent::bIsVisible` semantically probably controls the minimap icon, not 3D visibility.)

### Guard / fallback advice

- Never dereference `actor+0x538`. If keeping the code path, validate the pointer (alignment, module range, vtable in module) and expect it to fail; log a one-time diagnostic instead of spamming.
- If a correct visibility component pointer is obtained later: read `CharactersWithVisibility` at +0x108 (ptr/num/max), require num<=64 and each entry a plausible module object with vtable; don't read +0x118 as an array. Check `bSeenByResult` (0x100) separately.
- Until proven otherwise, label that check "team sight (experimental)", not "visible to me"; keep ESP drawn for all known enemies. Use color/brightness only as a hint.
- Cheap non-visual alternative: read `UShooterCharacterMinimapComponent::bIsVisible` only if you have that component; no reliable current render LOS heuristic was found in the dump (`LastRenderTime/LastSubmitTime` are not present in the 13.11 generated headers). The debug snapshot has `VisibleEnemies` / `VisibleEnemyOutlines` arrays at `FShooterSnapshotPlayer+0xE0/+0x110`; again availability unverified.

## 5. Other ESP-relevant current offsets (13.11 dump)

All are High confidence as dump fields (names/types/offsets); "usefulness" notes are interpretation.

### AShooterCharacter (base 0x860, own fields start 0x888)

| Offset | Field | Type |
|---|---|---|
| 0x0A20 | `AbilitiesAndBuffs` | `UAresAbilitySystemComponent*` |
| 0x0A68 | `FogOfWarComponent` | `UShooterCharacterFogOfWarComponent*` |
| 0x0A70 | `VisionComponent` | `UShooterCharacterVisionComponent*` |
| **0x0C08** | **`Inventory`** | `UAresInventory*` (confirmed) |
| **0x0C70** | **`DamageHandler`** | `UDamageableComponent*` (confirmed) |
| 0x1120 | `MaxShield` | float |
| 0x1124 | `MaxOvershield` | float |
| 0x1128 | `ShieldDegenerationPerSecond` | float |
| 0x13D8 | `DataAsset` | `TWeakObjectPtr<UCharacterDataAsset>` |
| 0x151D | `bIsPlayerCharacter` | bool |
| **0x1524** | **`NumPointsNeededForUltimate`** | int32 (Net) |

Note: no visibility-component pointer is present in the character block at all (see §4). Character's own fields start 0x888, so anything below that is ACharacter/APawn/AActor.

### AShooterPlayerState (own fields start 0x7B0; inherits AAresPlayerStateBase/APlayerState)

| Offset | Field | Type |
|---|---|---|
| **0x0BB8** | `SpawnedCharacter` | `AShooterCharacter*` |
| **0x0BC0** | `PossessedCharacter` | `AShooterCharacter*` |
| **0x0BC8** | `bUltimateActive` | bool (Net) |
| **0x0BCC** | `NumUltimatePoints` | int32 (Net) |
| **0x0BD0** | `TotalAcquiredUltimatePoints` | int32 |
| **0x0BD4** | `NumRefundableUltimatePoints` | int32 |
| **0x0BE8** | `DesiredClass` | FGuid (Net) |
| **0x0BFA** | `bUseAgentNameAsPlayerName` | bool |
| 0x08B8 | `PlayerIconsComponent` | `UPlayerIconsComponent*` |
| 0x0A08 | `PlayerInfo` | `AOwnerExclusivePlayerInfo*` |

Ultimate-ready can be estimated as `NumUltimatePoints >= NumPointsNeededForUltimate` (character 0x1524), but the dump does not give a ready flag on PlayerState; `bUltimateActive` only means currently active. (High for fields, Medium formula.)

### AAresPlayerStateBase / APlayerState

| Offset on player state | Field | Type / source |
|---|---|---|
| **0x06A8** | `TeamComponent` | `UBaseTeamComponent*` (confirmed; line 34614) |
| 0x06C0 | `AuthMegapacketGameName` | FString; line 34617 |
| 0x06D0 | `AuthMegapacketTagLine` | FString; line 34618 |
| 0x0734 | `CompetitiveTier` | int32 (Net) |
| 0x0748 | `SpectatedPlayer` | `AAresPlayerStateBase*` (Net) — the person you spectate, not a count |
| 0x0758 | `AssignedTeamState` | `ABaseTeamState*` |
| 0x0468 | `PlayerId` | int32 (APlayerState) |
| 0x046C | `Ping` | uint16 |
| 0x046F | `bIsSpectator` (bit 1), `bIsABot` (bit 3) | 1-byte bitfield |
| **0x0508** | **`PlayerNamePrivate`** | FString (Engine) |

Team: `UBaseTeamComponent` is only 0xE8 bytes (OnTeamChanged delegate at 0xD8). Team id at +0xE8 exists only on subclasses: `UNumberedTeamComponent::TeamNumber` **int32 at 0xE8** (this is what the existing reader is effectively reading), `USimpleTeamComponent::TeamName` FName at 0xE8, `UBombTeamComponent::Team` EAresTeam at 0xE8, `UTeamRoleComponent::TeamRole` at 0xE8. A 13.11 read of int32 at `TeamComponent+0xE8` is valid only when the component is `UNumberedTeamComponent`; the lead reports it works, so likely that is the runtime class on player states. If it yields garbage, check component class/vtable before trusting it.

### UAresInventory (from AShooterCharacter+0xC08)

| Offset | Field | Type |
|---|---|---|
| 0x01B8 | `ItemSlots[0x11]` | array of 17 `UItemSlot*` |
| 0x0240 | `ItemsTrashedThisRound` | TArray |
| 0x0268 | `DesiredEquippable` | `AAresEquippable*` |
| **0x0278** | **`PreviousDesiredEquippable`** | `AAresEquippable*` — **not CurrentEquippable** |
| **0x0280** | **`CurrentEquippable`** | `AAresEquippable*` |
| 0x0288 | `bInitialEquippableChanged` | bool |
| 0x0314 | `DesiredEquippableStartTime` | float |
| 0x0330 | `ShooterCharacterOwner` | `AShooterCharacter*` |

Uses previous/current layout from [ShooterGame_classes.hpp:30814-30815](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L30814). `iReignV`'s `CurrentEquippable=0x278` is off by 8 in 13.11 — it would return `PreviousDesiredEquippable`.

`AAresEquippable` ([ShooterGame_classes.hpp:5179](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L5179)) fields useful for identity: `OwningPrimaryDataAsset` 0xFA8 (UAresBasePrimaryDataAsset*), `SkinDataAsset` 0xFB0, `InventoryIcon` 0xF30 (UTexture*), `LastFiringCharacter` 0x10A8. There is no direct UAmmoComponent pointer in its UPROPERTY list.

### Ammo

`UAmmoComponent` ([ShooterGame_classes.hpp:15131](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L15131)), inherits `UResourceComponent`:

| Offset | Field | Type |
|---|---|---|
| 0x010C | `PredictedResourceAmount` | int32 (base) |
| 0x0110 | `AuthResourceAmount` | int32 (Net, base) |
| 0x0128 | `bInfiniteReserveAmmo` | bool |
| **0x012C** | **`Ammo`** | int32 |
| **0x0130** | **`MaxAmmo`** | int32 |
| 0x0138 | `ReserveComponent` | `UAmmoComponent*` |

These are current ammo fields, but **the bridge from CurrentEquippable to its UAmmoComponent is not in the SDK UPROPERTY dump** (no `UAmmoComponent*` field was found on AAresEquippable; related holders: `UReloadStateComponent::RegisteredAmmoComponent` at 0x5A0, `UAmmoResourceVisualizationComponent::AmmoComponent` at 0xF8). Getting there likely needs component enumeration or another path; not a drop-in offset. Do not reuse old `MagazineAmmo+0x100/0x120` values as 13.11 facts: they correspond to old layouts (13.11 `AuthResourceAmount` is 0x110 and the class is UAmmoComponent-based).

### Spike / bomb / spectator count / abilities

- **Spike timer / defuse progress:** no matching fields found in the 13.11 class dump. The old 12.05 values (`time_remaining_to_explode=0x5A8`, `planted_at_site=0x5B8`, `current_defuser=0x5C0`, `defuse_progress=0x5D0`, `current_defuse_section=0x5F0`) could not be tied to any 13.11 class and must be treated as stale/unverified. `AAresPlantedBomb` (line 33898) has no fields. Only weak hints: `UShooterCharacterMinimapComponent::bHasBomb` 0x690, `UBombMinimapComponent::HoldingBombComponents` TSet 0x6B0, `UAresAttributeSet::BombPlantTime` 0x8C8 / `BombDefuseTime` 0x8D8 (FGameplayAttributeData, not live timer), and the debug snapshot's `SpikeSpottedLocationID` (FString at FShooterSnapshotPlayer+0x1A8).
- **Spectated count:** not found. Only `AAresPlayerStateBase::SpectatedPlayer` at 0x748 (pointer to watched player) and `UHUDPlayerModel::SpectatorCountUpdateRate` 0x280 / `LastSpectatorCountUpdate` 0x284 (timers, not the count) exist. No `SpectatorCount` int in the class dump. Don't invent one.
- **Abilities:** only `AShooterCharacter::AbilitiesAndBuffs` 0xA20 (`UAresAbilitySystemComponent*`) and `AbilityUIOrder` 0xB70 (TArray<EAresItemSlot>) are verified; no charge/cooldown values were extracted. `UPlayerStateAllAbilityRechargeComponent::AgentUltimateCooldownMap` 0x178 is a TMap<FName,int32> but parent/reach unknown.
- **Weapon name/identity:** CurrentEquippable pointer (inventory 0x280) + equippable `OwningPrimaryDataAsset` 0xFA8 / `InventoryIcon` 0xF30. Reading a human-readable weapon name from the data asset was not verified in this pass.

## 6. iReignV 13.11 list — what to trust, what to drop

| Value in iReignV Offsets | 13.11 SDK reality | Verdict |
|---|---|---|
| `GWORLD = 0xD6632A0` | not in this dump (GWorld=0 in Basic.hpp) | last-changed offset; lead's working value; use it |
| `damage_handler = 0xC70` | `AShooterCharacter::DamageHandler` 0xC70 | correct |
| `inventory = 0xC08` | `AShooterCharacter::Inventory` 0xC08 | correct |
| `health=0x200`, `max_health=0x204` | `UDamageableComponent::CachedLife[0].Life/.MaximumLife` | correct |
| `shieldtype=0x118`, `shieldlife=0x124`, `shieldmaxlife=0x128` | delegates `OnPreDeath` / inner / `OnRespawn` | **wrong/stale** |
| `VisibilityComponent=0x538` | inside ACharacter BasedMovement.Location.Y | **wrong** |
| `CharactersWithVisibility=0x118` | on UVisibilityComponent 0x118 = EnemyVisibility enum; array is 0x108 | **wrong** |
| `bIsVisible=0x521`, `bLocalObserver=0x550` | inside BasedMovement.BoneName/Rotation on character; on minimap component flags are 0x691/0x6D0 | **wrong for character** |
| `CurrentEquippable=0x278` | 0x278 = PreviousDesiredEquippable; CurrentEquippable = 0x280 | off by 8 |
| `CharacterPortraitMinimapComponent=0x1210`, `ShooterCharacterMinimapComponent=0x1218` | on AShooterCharacter those are OnBecomeViewTarget/OnEndViewTarget delegates | **wrong** |
| `team_component=0x6A8`, `team_id=0xE8` | TeamComponent 0x6A8 confirmed; +0xE8 TeamNumber exists only on UNumberedTeamComponent | likely OK (lead's runtime works) |
| `camera_manager=0x528` etc. | APlayerController::PlayerCameraManager 0x528 confirmed | OK |
| `last_submit_time=0x4A8`, `last_render_time=0x4AC` | not present in dump headers | unverified |

Do not “fix” the shield or visibility bars using the old numbers; they will read delegate/NET-encoded data as floats/pointers and may produce NaNs, huge values, or crashes if dereferenced. If the code already uses them, add validation/fail-closed.

## 7. Concrete next probes (read-only on the running game by the lead; not done here)

1. **Shield index:** at `DamageHandler` (AShooterCharacter+0xC70), read bytes 0x1F8..0x220; print `bAlive`, `CachedLifeValid[4]`, and the 8 floats at 0x200..0x21C for a known player (self/teammate/enemy). Check which pair changes on armor purchase/damage; expect 25/50 maxima. Compare 0x208/0x20C against HUD. If confirmed, use that pair as current/max shield; `MaxShield` at char+0x1120 is the config upper bound.
2. **Name:** read `PlayerState+0x508` as FString with bounded Num (0..64) and size; log; compare with scoreboard and with `+0x6C0`/`+0x6D0`. Check `bUseAgentNameAsPlayerName` at 0xBFA. Expect agent name or generic name for opponents who enabled Riot ID privacy.
3. **Agent:** try to determine whether `UWorldStateSnapshotDebugComponent` exists on GameState/PlayerState/Controller in a normal live match (if component enumeration is added). If yes, read `component+0xE0` snapshot → Teams 0x40 → Players 0x18 → AgentName 0x14 / health etc. Else plan weak-pointer resolution of `AShooterCharacter+0x13D8` and FName read of `UCharacterDataAsset+0x1B0/0x1BC`.
4. **Visibility:** confirm `actor+0x538` is not a pointer (expect failure). Do not re-use the old path. If you add component enumeration, look for `UShooterCharacterMinimapComponent` → +0x6B8 `VisibilityComponent` → +0x108 array; treat as experimental/team sight. Keep drawing all players by default.

## 8. Low-quality sources rejected (do not use as offsets evidence)

- `mertzdev1/ValorantExternalCheat` (last commit May 31, 2026) is **repurposed FiveM code**: its `Classes.hpp` has `FiveM` namespace, `hk_Ped`, weapon hash table etc.; despite the repo name it is not a VALORANT offset source.
- `canocscancaps/valorant-esp-overlay` (pushed 2026-12-19) and `vinodkumar-s/valorant-esp-overlay` are HTML/Docker landing-page style repos, not cheat/memory code. Multiple 2026-12 "Valorant Cheat 2026 / Working 19 December 2026" repos are tiny Python marketing/spam repos. Ignore their claims.
- Search engines returned AI-generated "skill" pages (shannon-ai.com, skillsmp.com) with April 2026 offset lists that label themselves unverified; not used as facts here.
- No public 13.11 cheat source that actually consumes these shield/visibility fields was found. grep.app/Sourcegraph returned no hits for `shieldlife`, `shieldmaxlife`, `bLocalObserver`, `CharactersWithVisibility` in indexed public repos; this does not prove absence, but means there is no extra usage evidence beyond the iReignV list. The only authoritative evidence is the 13.11 SDK dump itself.

## 9. Quick reference: exact pinned source links used for offsets

- 13.11 `UDamageableComponent` + delegates + CachedLife: [ShooterGame_classes.hpp L19428-L19452](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_classes.hpp#L19428-L19452)
- `FHealthValue` {Life, MaximumLife}: [ShooterGame_structs.hpp L30685-L30690](https://github.com/hadevn/Valorant-SDK-2024/blob/b9684ad61304117d6af56ecfe595d9425123514a/5.3.2-6022148%2B%2B%2BAres-Core%2Brelease-13.11-ShooterGame/CppSDK/SDK/ShooterGame_structs.hpp#L30685-L30690)
- AShooterCharacter (class at L109656): Inventory L109724, DamageHandler L109730, MaxShield L109843; own class fields list from 0x888.
- AShooterPlayerState (class at L82790): Spawned/Possessed/ultimate fields L82845-L82856; PlayerIconsComponent 0x8B8; DesiredClass L82853.
- APlayerState PlayerNamePrivate L17338 in Engine_classes.hpp; PlayerId/Ping bits around L17315-17338.
- AAresPlayerStateBase: TeamComponent L34614, AuthMegapacketGameName L34617, TagLine L34618, SpectatedPlayer L34624.
- UVisibilityComponent L10926; fields L10931-L10938; EnemyVisibility at L10934.
- UShooterCharacterMinimapComponent L110356; bHasBomb L110364, bIsVisible L110365, VisibilityComponent L110374, bLocalObserver L110377.
- UAresInventory: CurrentEquippable L30815, PreviousDesired L30814.
- UAmmoComponent L15131-L15139 (Ammo 0x12C, MaxAmmo 0x130, ReserveComponent 0x138).
- UCharacterDataAsset L23430; DeveloperName L23443, ShippingName L23444.
- FShooterSnapshotPlayer L34116-L34150; AgentName L34120, HealthPoints L34123, ShieldPoints L34124, ShieldType L34126, AmmoInMag L34128, AmmoReserves L34129.
- UWorldStateSnapshotDebugComponent L118135; DebugWorldStateSnapshotStruct L118139.
- 13.11 `Basic.hpp` globals: AppendString 0x018E3700, GetNameEntry 0x018E4310, GNames 0x0D854500, ProcessEvent 0x01B43A70, ProcessEventIdx 0x53; GObjects=0, GWorld=0 in published SDK (use own resolvers).
- 12.05 comparable list: [Scribd 1025093943](https://www.scribd.com/document/1025093943/1).
- iReignV latest raw: [Offsets @ 11a3900](https://github.com/iReignV/Valorant-Offsets/blob/11a390027bf9e8c0656bf87004c79eace08ccc66/Offsets); commit: [11a3900](https://github.com/iReignV/Valorant-Offsets/commit/11a390027bf9e8c0656bf87004c79eace08ccc66).
