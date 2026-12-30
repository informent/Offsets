# Freebase - game offsets

Public offset reference for the Freebase game builds. This repository contains **offsets and research notes only**. Cheat source and binaries live in private repositories.

| Game | Build | Files |
| --- | --- | --- |
| ROB RUN | 27754565 (2026-12-29 update) | [`ROB-RUN/27754565/ROB-RUN_OFFSETS_2026-12-29.txt`](ROB-RUN/27754565/ROB-RUN_OFFSETS_2026-12-29.txt) |
| ROB RUN | 27672270 | `ROB-RUN/27672270/` — `SDK_CHAIN_MAP_27672270.md`, `rva_map_27672270.json` |
| ROB RUN | 27506826 | `ROB-RUN/27506826/offsets_27506826.tsv` |
| ARC Raiders | CL-1479628 | `ARC-RAIDERS/CL-1479628/` — `offsets.ini`, `offsets.h`, `ARC_Raiders_offsets_CL-1479628.txt` |
| VALORANT | 13.11 · 6022148 | `VALORANT/6022148/research_offsets.md` |
| WARDOGS | CL-548173 | `WARDOGS/CL-548173/offsets.h` |
| R6S | 27413004 | `R6S/27413004/` — `offsets.ini`, `offsets.json`, `README.md` |
| Roblox Rivals | 52ce6b53 | `ROBLOX/52ce6b53/rbxoffsets_52ce6b53_verified.hpp` / `.json` |
| Roblox Rivals | dad5a61e | `ROBLOX/dad5a61e/rbxoffsets_dad5a61e_verified.hpp` / `.json` |

## ROB RUN 27754565

The 2026-12-29 update file is the full catalog dump for Steam build **27754565** (Unity 6000.3.29f1, IL2CPP metadata v39). GLYPH v0.8 supports 27754565 and keeps 27672270 support; see the private `informent/GLYPH` repo (release `v0.8`) for the source and binary bundle.

## Roblox Rivals dad5a61e

Verified rbxoffsets dump for Roblox Player **0.751.0.7511608** (`version-dad5a61e875c45b3`), 1697 offsets. Against 52ce6b53 the only changed value in the shared reflected set is `FakeDataModel.Pointer` (`0x940D350` -> `0x940F410`).

The reflected dump does not include the engine-internal globals. Those were pulled from a live dad5a client for NOCTURNE v0.7.0: `VisualEngine` is `0x8E898F8`, `FakeDataModel` is `0x940F410`, and `VisualEngine::ViewMatrix` stays `0x1B0`. The layout offsets carried over from 52ce6b53. See [`ROBLOX/dad5a61e/NOCTURNE_engine_globals.md`](ROBLOX/dad5a61e/NOCTURNE_engine_globals.md).

## Notes

- Offsets are version-specific. A game update needs a fresh dump.
- VALORANT offsets are embedded in the private source; `research_offsets.md` is the documented research record.
- R6S offsets are partial/runtime-verified; read `R6S/27413004/README.md` before using.
- No cheat binaries, tokens, cookies or account data belong here.
- Use at your own risk. No ban guarantee.
