# Roblox dad5a61e - engine globals for NOCTURNE

Live-verified on Roblox Player `0.751.0.7511608` (`version-dad5a61e875c45b3`) on 2026-12-30.

| Field | Offset |
| --- | --- |
| `Engine::VisualEngine` (module RVA) | `0x8E898F8` |
| `Engine::FakeDatamodel` (module RVA) | `0x940F410` |
| `VisualEngine::ViewMatrix` | `0x1B0` |

The rest of the NOCTURNE layout that was checked on the live client, unchanged from 52ce6b53:

| Field | Offset |
| --- | --- |
| `FakeDataModel::RealDataModel` | `0x1F8` |
| `DataModel::Workspace` | `0x168` |
| `Workspace::CurrentCamera` | `0x4D0` |
| `Player::LocalPlayer` | `0x118` |
| `Player::Character` | `0x2D0` |
| `Player::CameraFieldOfView` | `0x39C` |
| `Humanoid::MaxHealth` | `0x1A0` |
| `Humanoid::HipHeight` | `0x188` |
| `Humanoid::JumpPower` | `0x19C` |
| `Humanoid::MaxSlopeAngle` | `0x1A4` |
| `Humanoid::WalkSpeed` | `0x1C8` |
| `Humanoid::UseJumpPower` | `0x1D9` |
| `BasePart::Primitive` | `0x178` |
| `Primitive::Position` | `0xD4` |
| `Primitive::Rotation` | `0xB0` |
| `Primitive::Size` | `0x1C4` |
| `Camera::Position` | `0xE4` |
| `Camera::Rotation` | `0xC0` |

`FakeDataModel::Pointer` and `VisualEngine::Pointer` are the only module globals that moved between 52ce6b53 and dad5a61e in the shared reflected set.
