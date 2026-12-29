# Rainbow Six Siege build 27413004 runtime-verified offsets (partial)

Generated: 2026-12-22 05:34:11 UTC

## Status

**RUNTIME VERIFIED, PARTIAL.** Two 64-bit global pointer slots, their used object bytes, and the live camera field layout were read and validated from the actual protected `multiexe\RainbowSix.exe` process. This is not a complete cheat SDK yet: no entity list or actor layout was certified.

Verified here means the slot was read at the live ASLR address, resolved to a committed heap object, and the dereferenced object was checked against the real aligned machine code that uses it. The old manager names remain hints, not proven class identities.

## Runtime-verified camera layout and anchor

Recovered from eight live `c_camera` objects in PID 1624. The usable pointer is `O`, the real vtable object with `[O] = image base + 0x134F2E58`. All field offsets below are relative to **O**:

| O-relative offset | type | meaning |
|---:|---|---|
| `+0x180` | 16 floats | view matrix 4x4 |
| `+0x1C0` | 16 floats | projection matrix 4x4 |
| `+0x200` | 16 floats | final view-projection matrix for world-to-screen |
| `+0x300` | 3 floats | camera world position |
| `+0x340` | 2 floats | render resolution, observed `1904x1044` |

For all eight objects `float32(view) @ float32(projection)` equals the `+0x200` matrix within about `1.7e-6` to `5.0e-6`. The forward column `(m3,m7,m11)` plus position projects to the render center. The matrix changed while the view rotated and stayed algebraically consistent; position and resolution stayed fixed.

Anchor chain: global RVA `0x1447F2F8` contains encoded pointer `E`. With the live thread pointer guard, `P = ((E XOR hi) - lo) mod 2^64 = 0x156eed920`. `P+0xBF0` holds vtable `base+0x13659C20`. `P+0xDD0` is an inline table of `c_camera* O` pointers; validated indices are `11,53,54,56,58,59,63,64`, yielding the eight objects above. The guard values are session/thread-specific, so in a new run relocate `P` using the self-validating stack-cookie scan or the camera vtable scan described in `CAMERA_VERIFICATION.md`. The earlier report's `C = O-0x40` explains the former +0x240/+0x340/+0x380 numbers; those are not the canonical anchored-pointer offsets.

Static callback RVA `0x332F470` writes these matrices; the legacy-shaped update container is RVA `0x32948D0`, with camera pointers at `0x3294BF8` from `[rdi+0xFB8]` and alternate `[rdi+0xFC8]`. Full evidence is in `CAMERA_VERIFICATION.md` and `evidence/camera-objects-*.json`.

## Verified pointer slots

The image base during verification was `0x7ff68ef50000`. The client is ASLR-enabled, so use the **RVA** plus the process image base; the observed values below are examples only and change per launch.

### 1. Global pointer at RVA `0x145768F0`

- Preferred-base VA: `0x1545768F0`.
- Live slot VA: `0x7ff6a34c68f0` at base `0x7ff68ef50000`.
- Read as a 64-bit pointer: `0x000000002585ad38` (example value for this session).
- The value points to a committed private RW region starting at `0x2585a000` (size `0x36000`), so it is a real object pointer rather than a small integer.
- Code at RVA `0x1136820` is `mov r8, qword ptr [rip + 0x134400c9]`, which loads this exact slot, followed by `cmp byte ptr [r8 + 0x31], 0`.
- Eight aligned loader sites in the same function family converge on this slot (`0x1136820`, `0x1136840`, `0x1136869`, `0x1136F43`, `0x11370EB`, `0x1137393`, `0x1137494`, `0x113765F`).
- Field used by that code: **pointer + `0x31`**, an 8-bit value. Observed byte at verification: `0`.
- Legacy label: InputManager pattern cluster. The runtime pointer and the `+0x31` access are verified; the class name is not.

### 2. Global pointer at RVA `0x144804D8`

- Preferred-base VA: `0x1544804D8`.
- Live slot VA: `0x7ff6a33d04d8` at base `0x7ff68ef50000`.
- Read as a 64-bit pointer: `0x000000007b478280` (example value for this session).
- The value points to a committed private RW region starting at `0x7b478000` (size `0x8000`).
- Code at RVA `0x117EA11` is `mov rax, qword ptr [rip + 0x13301ac0]`, followed by `mov byte ptr [rax + 0x50], 1`.
- Field used by that code: **pointer + `0x50`**, an 8-bit value. Observed byte at verification: `1`.
- Legacy label: Outline Thickness / Glow state. The runtime pointer and the `+0x50` byte write are verified; the class name is not.

## Copy-paste constants

```cpp
// Rainbow Six Siege Y11S4.1.0, Steam build 27413004, multiexe\RainbowSix.exe
constexpr std::uint64_t kInputGlobalRva        = 0x145768F0ULL; // read qword -> object
constexpr std::uint32_t kInputObjectFlagOffset = 0x31;          // code tests this byte

constexpr std::uint64_t kOutlineGlobalRva        = 0x144804D8ULL; // read qword -> object
constexpr std::uint32_t kOutlineObjectFlagOffset = 0x50;          // code writes 1 here
```

`source/r6s_verified_offsets.hpp` provides the same constants with accessor helpers.

## What is still not recovered

- GameManager, FovManager, RoundManager, GlowManager, ProfileManager, NetworkManager globals.
- Current entity list / actor pointer / controller chain.
- Current camera view-projection matrix or its field offset.
- Current actor position, bounds, id, status, health, team, dead, or local-player offsets.
- Any demonstrated world-to-screen chain.

The June 2025 `rainbow-external` field numbers in `legacy/` did not validate against the live 2026 match. They are retained as a reference only and must not be used as current offsets.

## Evidence

- `evidence/runtime-verified.json` has the raw read results: PID, image base, slot bytes, object pointer, object bytes, field values and the 21.6 MB runtime `.data` snapshot hash.
- `RUNTIME_VERIFICATION.md` explains the read path and validation in more detail.
- `SHA256SUMS.txt` covers the finished package.
