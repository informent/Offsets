# SDK_CHAIN_MAP — 27672270 (structural mapping, GUPS-renamed game types)

Sources: new dump `C:\Users\bryso\Downloads\Arc Raiders\.orchestration\sdk27672270\dump.cs` (+ script.json), old dump `ROBRUN\sdk\27506826\dump.cs`, `docs\offsets_27506826.tsv`. Method: layout/ctor-signature/TDI-adjacency/anchor matching, NOT names. Static only — VM verification still required. Confidence rule: HIGH only with concrete signature evidence; position-only matches marked MEDIUM; guesses marked SPECULATIVE.

## CORRECTION to earlier Lens.md
- `zbt` (TDI 6700) is **NOT** BattleEntitiesModel. It has 4 `jjr<exf>` fields + bool methods (a subscription/set-like class).
- The entities **interface** is `zbw` (TDI 6701, `IBattleEntitiesModel` equivalent), held at **zdd+0xC0**. Concrete class = **`zxl`**.
- `eqj` (not `yvt`) is WorldEntitiesModel — proven by ctor-parameter anchor (below). `yvt` (zdd+0x518) remains UNRESOLVED.

## Mapped types (old 27506826 -> new 27672270)

| Old type | Old TDI | New name | New TDI | Confidence | Key evidence |
|---|---|---|---|---|---|
| BattleModel | — | `zdd` | 6580 | HIGH (prior) | 200 fields, slot matches |
| BattleCameraModel | — | `kjt` | 9824 | HIGH (prior) | at zdd+0x360; Quaternion/Vector3 layout; TypeInfo 0x8B82F68 |
| IBattleEntitiesModel | — | `zbw` (interface) | 6701 | HIGH | props: Player(nub), SelfPlot(nos), Item(ndj), ValueCollection<int,ndj>, lr<xzw,yif> alarm map |
| BattleEntitiesModel | 5546 | `zxl` | 6562 | HIGH-MED | implements zbw; static `xz<rt<rj>>`/`xz<rh<rj>>` @0x0/0x8 = old static Pool<Timeline…Grenade> pair; `Dictionary<int,ndj>` @0x58 = old _models; backings: Player(nub)@0x40, SelfPlot(nos)@0xA8, EntityModels(lr<int,ndj>)@0xD0. **Layout REORDERED vs old — old BEM offsets invalid.** |
| PlayerEntityModel | 8771 | `nub` | 10954 | HIGH | .ctor 1:1 with old PEM .ctor incl. unrenamed `ISetNow` anchor (param 9): `(int, tws, ilb, izw, yiu, xfe, oev, eqj, ISetNow, htb)`; ServerModel getter `dusg`->ilb, ClientModel getter `dusx`->nui |
| BattleCharacterModel | 4336 | `ilb` | 4337 | HIGH | TDI adjacent to old 4336; `int` @0x38 = old Id; `yzp<dnj>` (IPrimitiveModel<T>-shaped generic) @0xC8 = old CharacterControllerState; nub ctor param 3 = serverModel; eqj holds `Dictionary<int,ilb>` pair |
| PlayerClientModel | 8770 | `nui` | 10953 | MED-HIGH | `: hvo` = CharacterClientModel equivalent; `ybu<string>` @0x208 = old `RequestModel<string>` @0x1F0 (LastSpawnPlotVehicleRequest); exactly one float (old AccelerationWeightSpeed); 3 array fields (old Equip/Pockets/Inventory contexts). Own fields start 0x150 (old 0x138) — **layout reorganized, offsets NOT 1:1** |
| WorldEntitiesModel | 3364 | `eqj` | 3365 | **HIGH** | TDI adjacent 3364→3365; nub ctor param 8 anchor; **`Dictionary<int,ilb>` pair @0x10/0x18** = old _notSpawnedBattleCharacters/_battleCharacters (unique pattern); `Dictionary<int,yif>` @0x30 = old _securityAlarms (yif cross-anchored via zxl alarm map); field sequence continues positionally through 0x310 |
| PlayerRotationInputModel | 8774 | `nuz` | 10957 | MED-HIGH | at zdd+0x40 (old rotationInput slot); `: jah` = IRotationModel equiv; distinctive pattern: 3 public get-only floats + 3 private float setters (= old explicit IRotationModel.Yaw/Pitch/Roll setters) + public Quaternion get/set + public Vector2 get/set. **Internal layout CHANGED** (see detail §2) |
| HealthModel | 3946 | `yfb` | 3947 | **HIGH** | TDI adjacent 3946→3947; fields `jjh<int>`@0x10 (_health), `yzp<bool>`@0x18 (_isDead), int@0x20 (_maxAmount), int@0x24 (_criticalHealth) — exact old layout; 6 props same order/types (IsDead, IsFull, IsCriticalHealth, Ratio, MaxAmount, Amount → avrh/avrp/avrt/avrw/avrc/avrf); .ctor(jjh<int>, yzp<bool>, int, int); method family `xeh(int)` @0x41AE260 (old SetHealth/Damage/Heal @0x41DFxxx region) |
| IEntityModel | — | `ndj` | ? | HIGH | zbw Item/EntityModels value type |
| RecoilModel | 7911 | `kce` | 9757 | MEDIUM | public `Vector2` @0x10 (old sole field) + shared empty .ctor RVA 0x748710 (old RecoilModel .ctor was shared-empty too); **but** kce adds 3 private Vector2 @0x18/0x20/0x28 (likely inlined target/random/current recoil — new vs old). Held by nui (PCM) @0x2D8 (old PCM+0x2B8). Rejected candidates: `kfq` (ISetNow×2+longs = cooldown model), `hik` (int/ndj/iaa/floats). Confirm at runtime: Vector2@kce+0x10 must change while firing. |
| PlotEntityModel | — | `nos` | ? | MED | zbw.iljv + zxl backing @0xA8 |

### Interface/type aliases discovered
- `jjh<T>` = old `IPrimitiveData<T>`; `yzp<T>` = old `IPrimitiveModel<T>`; `ybu<T>` = old `RequestModel<T>`; `lr<K,V>` = old `ReadOnlyDictionaryNonAlloc<K,V>`; `ISetNow` unrenamed.
- `ilb` = BattleCharacterModel; `ndj` = IEntityModel; `yif` = SecurityAlarmModel; `xzw` = LocationSecurityAlarmDescription; `yrs` = PlotModel; `eqj` = WorldEntitiesModel; `yof` = PhysicsScene (zbw.azay); `ykj` = PhysicsBodies (zbw + zxl+0x10 + zdd+0x520).

## 1. WorldEntitiesModel `eqj` field offsets (for ESP)
| Offset | New field | Old equivalent | Confidence |
|---|---|---|---|
| 0x10 | `Dictionary<int, ilb>` ypxx | _notSpawnedBattleCharacters | HIGH |
| 0x18 | `Dictionary<int, ilb>` ypxd | **_battleCharacters (main ESP list)** | HIGH |
| 0x20 | `Dictionary<int, igd>` | _containers (igd=ContainerModel?) | MED |
| 0x28 | `Dictionary<int, iri>` | _accessEntities | MED |
| 0x30 | `Dictionary<int, yif>` | _securityAlarms | HIGH (type anchor) |
| 0x38 | `Dictionary<int, yhe>` | _loots | MED |
| 0x40 | `Dictionary<int, ygn>` | _vehicleLoots | MED |
| 0x48 | `Dictionary<int, ymh>` | _doors | MED |
| 0x50 | `Dictionary<int, ypq>` | _kinematicObjectsControllers | MED |
| 0x58 | `Dictionary<int, yxx>` | _vehicles | MED |
| 0x60 | `Dictionary<int, iii>` | _cars | MED |
| 0x68 | `Dictionary<int, ycq>` | _helicopters | MED |
| 0x150 | `Dictionary<int, yrs>` | (yrs=PlotModel via zxl) | MED |
| 0x320 | `Dictionary<xzw, yif>` | security alarms by description | MED |
Sequence preserved positionally at least through 0x310 (70+ dicts); beyond that unverified.

## 2. nuz (PlayerRotationInputModel) detail
Fields: float `bpta`@0x10, Vector2 `bptz`@0x14 (public), Vector2 `bptl`@0x1C (private), float `bptr`@0x24, float `bpto`@0x28, Quaternion `bptk`@0x2C (public get/set), Quaternion `bptu`@0x3C (private).
- 3 float getters: `dusj`/`dugd` @0x940700, `dusf` @0x9406C0, `dusm`/`dusq` @0x7D3110. Public props azjh/azjp/azjt; private setters azjw/azjc/azjf (IRotationModel).
- Rotation ≈ `bptk`@0x2C (public Quaternion, matches old Rotation access) — MED. Look ≈ `bptz`@0x14 (public Vector2, matches old Look access) — MED.
- **Yaw/Pitch/Roll assignment: SPECULATIVE.** Old field order (yaw@0x10 first) suggests bpta@0x10=Yaw; old property order (Pitch, Roll, Yaw) suggests azjh=Pitch. Conflicting heuristics — resolve at runtime (move mouse, watch which float tracks).
- Old offsets (yaw 0x10, pitch 0x14, roll 0x18, Rotation 0x1C, Look 0x2C) are INVALID on 27672270.

## 3. nub (PlayerEntityModel) getters
- ServerModel: `dusg()` -> `ilb`, field `bppq`@**0x28** — HIGH.
- ClientModel: `dusx()` -> `nui`, field `bpts`@**0x30** — HIGH.
- Extra private `dusd()` -> `nui`, field `bptg`@0x38 — role unknown (old PEM had 2 getters only) — SPECULATIVE.
- PublicId: old `public readonly long`@0x28. New nub has TWO longs: `bppj`@0x18 (public readonly — matches old access pattern) and `bppm`@0x20 (private). Leaning bppj@0x18 — SPECULATIVE, needs runtime (compare with known player id).
- Field layout shifted: old ClientModel@0x18/ServerModel@0x20/PublicId@0x28 → new ServerModel@0x28/ClientModel@0x30, longs@0x18/0x20. Old offsets INVALID.

## 4. HealthModel/IntData chain
- HealthModel = `yfb` (HIGH, see table). Read health: `jjh<int>` (IPrimitiveData<int>) @yfb+0x10 → concrete instance is IntData-equivalent; isDead: `yzp<bool>` @yfb+0x18; maxAmount int@0x20; criticalHealth int@0x24.
- **IntData: UNRESOLVED.** Old `IntData : PrimitiveData<int>` had only .ctor(int,int,int). New candidates (ctor `(int,int,int)`): lines 100782, 102562, 146748, 152535 — four classes **sharing ctor RVA 0x50CCF80**, each with 3 int fields @0x10/0x14/0x18 (PrimitiveData<int>-family shape); plus line 123360 (RVA 0x5835340). Tie-break: TDI adjacency to old 32138, or runtime — read concrete klass of `yfb+0x10` object.

## 5. Remaining UNRESOLVED
- **RecoilModel=kce**: MEDIUM only (see table); runtime confirm via firing test.
- **`yvt`** @zdd+0x518: field CONFIRMED to exist (dump.cs 370789 `private readonly yvt <irbh>k__BackingField; // 0x518`) — earlier "class not found" was a grep artifact. NOT WorldEntitiesModel (that is `eqj` @zdd+0x528, dump.cs 370793). Old world slot was real; role of yvt still open.
- **nub PublicId**: bppj@0x18 vs bppm@0x20 (SPECULATIVE lean: bppj).
- **nuz yaw/pitch/roll**: role assignment SPECULATIVE (offsets confirmed).
- **kce extra Vector2s** @0x18/0x20/0x28: roles unknown (inlined recoil state hypothesis).
- ilb (BattleCharacterModel) full field map: only anchors verified (Id@0x38, Transform@0x58=ydb, yzp<dnj>@0xC8); rest not yet mapped.

## Usable anchors for glyph.cpp / Anvil map.json
- battle_model: `zdd` (TypeInfo 0x8AD3028)
- rotation_input: `nuz` @zdd+0x40 (offsets changed — re-derive; see §2)
- battle_entities: `zxl` via interface `zbw` @zdd+0xC0 (NOT +0x90)
- player_entity: `nub` — ServerModel `nub+0x28` (ilb), ClientModel `nub+0x30` (nui)
- battle_character: `ilb` — Id @+0x38 (offset preserved!), Transform @+0x58
- player_client: `nui` — recoil slot @nui+0x2D8 (kce, MED)
- world_entities: `eqj` (zdd+0x528) — **battleCharacters Dict<int,ilb> @eqj+0x18**
- health: `yfb` — health data @+0x10, isDead @+0x18, max @+0x20, crit @+0x24
- player_camera: `kjt` @zdd+0x360 (TypeInfo 0x8B82F68)
- CinemachineCamera TypeInfo: 0x8B37F08 (engine type, unchanged name)

All field offsets require VM/runtime verification before GLYPH uses them.

## 6. Validation pass — ESP/aim port (CONFIRMED-candidate vs UNRESOLVED)
- **ydb = ITransformModel equivalent, TDI 3453 = old TransformModel TDI** (interface `ydb : yzj, yby`). ilb+0x58 = ydb matches old BCM+0x58 ITransformModel slot — CONFIRMED (slot). Concrete transform class (6× float position data) NOT yet located: `: ydb` grep only hit `mek<ValueTuple<…, ydb, …>>` replication-binding classes (e.g. `uu : mek<ValueTuple<int, ydb, idd, ycd, izh>>`); direct implementor search still open.
- **idd (ilb+0x60, TDI 4125)** = old CharacterReplicatedTransformModel slot — plausible replicated-position source; layout unverified.
- **Health holder chain: UNRESOLVED.** `zig : vrz` (TDI 6656) holds `yfb`@0x58 + `nuz`@0x48 (ctor takes yfb) — candidate state/HUD model, but **no field of type `zig` exists anywhere in the dump** (grep empty) → no static ilb/zdd→zig→yfb path. Old BCM also had no HealthModel field. Resolve at runtime (read yfb via known HUD/state object or scan).
- CONFIRMED-candidate set for port: eqj+0x18 Dict<int,ilb> (ESP list); nub+0x28/+0x30 (server/client); ilb Id@0x38; zdd+0x360 kjt (camera); zdd+0x40 nuz (rotation, roles pending); zdd+0xC0 zbw/zxl (entities); yfb layout (health object itself).
- UNRESOLVED: concrete TransformModel floats; ilb→health path; IntData concrete; yvt@zdd+0x518; nub PublicId; nuz yaw/pitch/roll roles; kce recoil roles.

## 7. UPDATE 5 — aim/rotation + name/status + health path RESOLVED (dump-verified 2026-12-27)

### 7.1 nuz yaw/pitch/roll roles — RESOLVED via IRotationModel interface slots (HIGH for accessors)
Old dump (27506826, line 366431) explicitly labels IRotationModel impl slots: Slot4=get_Yaw, 5=set_Yaw, 6=get_Pitch, 7=set_Pitch, 8=get_Roll, 9=set_Roll. New nuz (dump.cs 544663, `: jah`) shows the same slot numbers with public getter sharing RVA with the slot-4/6/8 impl (same pattern as old):
| Role | Getter RVA | Setter RVA | Public prop |
|---|---|---|---|
| Yaw | `dusm`/`dusq` 0x7D3110 (Slot4) | `dugs` 0x14DB910 (Slot5) | `azjt` |
| Pitch | `dusf`/`dugg` 0x9406C0 (Slot6) | `dugx` 0x14DBA30 (Slot7) | `azjh` |
| Roll | `dusj`/`dugd` 0x940700 (Slot8) | `duge` 0x14DB640 (Slot9) | `azjp` |
- Property declaration order matches old (Pitch,Roll,Yaw public / Yaw,Pitch,Roll explicit) — dual-consistent.
- `dugy(float,float,float=0)` @0x14DBB50 = SetRotation(yaw,pitch,roll); `dugi(Quaternion)` @0x14DB760 = SetRotation(Quat).
- **Field offsets (write path):** Yaw ≈ `bpta`@0x10 (MED — first float, old _yaw was first). Pitch/Roll ∈ {`bptr`@0x24, `bpto`@0x28} — SPECULATIVE (layout interleaves Vector2s; no IL available). Runtime resolve: move mouse, log all 3 floats, or write via setter RVAs.
- Rotation Quat = `bptk`@0x2C (public, old-Rotation anchor); `bptu`@0x3C private Quat = NEW (likely target/aim rotation). Look V2 = `bptz`@0x14 (public) / `bptl`@0x1C (private).

### 7.2 ilb name/status/flags — old BCM offsets PRESERVED 1:1 (HIGH; ~40 consecutive fields match old tsv)
ilb (dump.cs 247257) mirrors old BattleCharacterModel field-for-field through ≥0x2B8:
- **Nickname**: `yzp<string>` @**+0x1C0** (old IPrimitiveModel<string>@0x1C0) — HIGH
- **IsDead**: `yzp<bool>` @**+0xF0** — HIGH; IsSprinting `yzp<bool>` @+0x148; HasArmor @+0x1B8; IsBackgroundReload @+0x208 — all HIGH
- Crouch `isy` @+0x160; Armed `ilk` @+0x200; Fire `yjx` @+0xC0 — offsets HIGH (types renamed)
- Role `yzp<evl>` @+0x210 (evl=PlayerRoleDescription, cross-anchored via method sigs); WeaponClickTickIndex `yzp<int>` @+0x1C8; ThreatenTs `yzp<long>` @+0x278; CenterPosition `yzj` @+0x298; RestoreHealth `ybk` @+0x218
- Velocity `ixf` @+0xB8 (offset HIGH; ixf internals unmapped); Transform `ydb`@+0x58; ReplicatedTransform `idd`@+0x60
- **Upgrades PORT_MATRIX C3/C4/C5 from UNRESOLVED to offset-RESOLVED.** Wrapper deref (yzp<T>/jjh<T> → concrete value) still needs one more level.

### 7.3 Health path — RESOLVED (static)
- ilb+0x10 = `izf` (PrivateModel equiv, TDI 4326; dump.cs 245998). **izf+0x1B0 = `yfb` (HealthModel)** — contiguous field run 0x10→0x1F8 verified (dump.cs 246002–246124).
- Route: **ilb → +0x10 (izf) → +0x1B0 (yfb)** → health `jjh<int>`@yfb+0x10, isDead `yzp<bool>`@+0x18, max int@+0x20, crit int@+0x24.
- izf extras: `yzp<long>`@0x1C8 + `yzp<bool>`@0x1E8 (candidate death/knockdown ts+flag); `ybu<T>` RequestModel run @0x98–0x148; `ytq/yjz/yjh/ycx/yld/ilo/yjl/yet/yit/ysa/ish/yad` @0x150–0x1A8.
- IntData concrete class still UNRESOLVED (only affects reading the raw int through the jjh<int> wrapper).
- (zig TDI 6656 also holds nuz@0x48 + yfb@0x58 — local-player presenter; not needed given izf route.)