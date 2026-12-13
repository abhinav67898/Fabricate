# Fabricate

Fabricate is a 2D automation and survival game, made using [raylib](https://www.raylib.com/). You'll start with nothing, then mine resources, build production Lines and then turn raw iron into mechanical units for futher development of your factory, all of this while fighting back a corruption, that'll slowly consume your factory.

Inspired by Factorio and Mindustry though.

[Download](https://github.com/abhinav67898/Fabricate/releases) · [Changelog](CHANGELOG.md) · [Devlogs](DevLogs/)

**Current Version:** `v.1.0.0-alpha6` - Alpha release

![Fabricate gameplay](assets/Screenshots/gameplay.png)

*An automated factory threatened by spreading corruption.*

## Working Mechanichs

- Explore a 100 x 100 tiled world filled with deposits of iron, copper and water.
- Mine those resources and build machines like DRILL to mind, CONVEYORS to transport, SMELTERS to convert their forms
- Build manufacturing chains that'll automate this progress
- Destroy Corruption before it destroys your factory.

## The Factory

There are a total of 11 machines available as of now, ranging from basic drills to assemblers. Each processing machine has it's own recipe, processing time and internal resource storage

| Machine | Input | Output | Time |
| --- | --- | --- | --- |
| Smelter | Iron ore | Molten iron | 3s |
| Caster | Molten iron | Iron ingot | 2s |
| Rolling mill | Iron ingot | Iron plate | 3s |
| Stamping press | Iron plate | Iron disk | 2s |
| Lathe | Iron ingot | Iron shaft | 4s |
| Gear hobber | Iron disk | Gear wheel | 4s |
| Assembler | Gear wheel + Iron shaft | Mechanical unit | 5s |

Splitters let you distribute items between two conveyors, allowing you to make multiple conveyor lines from one, and divide resources equally.

## Corruption 

Building factory is only half of the game, the other half is corruption.

Corruption has a main thing called the Corruption source, it attacks players coming too close to it, and spreads it roots across neighbouring tiles every five seconds. 

The more the source the faster the spawn rate, and faster the spread rate, corruption feasts on your machinery, and evey resources, with no way to restore them once corrupted.

**IT EATS EVERYTHING IN ITS PATH RAWWWWWW!! Except water, it fears it lol**

To destroy it you need to get in 2 tiles of it, and press "SPACE" to attack it, once all active sources are destroyed, you can clear corrupted tiles, but new sources can still spawn

- !! Losing all your health lets you respawn without losing your factory
- If the corruption reaches **80% of the world**, the run is lost, u'll have to start everything once again.

## Controls

| Key | Action |
| --- | --- |
| `W A S D` | Move |
| Left click | Mine, remove machines or clear inactive corruption |
| Right click / hold | Place machines / drag-build conveyors |
| `R` | Rotate the selected placement or conveyor under the cursor |
| `E` | Collect stored resources |
| `Space` | Attack the nearest source in range |
| `Enter` | Respawn or start again |
| `F11` | Toggle borderless windowed mode |

<details>
<summary>Machine selection</summary>

| Key | Machine |
| --- | --- |
| `1` | Mining drill |
| `2` | Conveyor |
| `3` | Storage |
| `4` | Smelter |
| `5` | Caster |
| `6` | Rolling mill |
| `7` | Stamping press |
| `8` | Lathe |
| `9` | Gear hobber |
| `0` | Assembler |
| `-` | Splitter |

</details>

## Download and run (Windows)

1. Download the Windows build from [GitHub Releases](https://github.com/abhinav67898/Fabricate/releases).
2. Run `Fabricate.exe` from the extracted folder, keeping any supplied DLLs alongside it.

This is an alpha build. Bugs and balance issues may still exist.

## Development

Fabricate is made using C++, raylib and piskel to create the graphics

The game is based on a tile based world, centralised manufacturing recipes and machinery.

| Version | Focus |
| --- | --- |
| Alpha 1 | Core gameplay |
| Alpha 2 | Refactoring and optimization |
| Alpha 3 | Storage and machine interactions |
| Alpha 4 | Smelting and resource processing |
| Alpha 5 | Advanced manufacturing |
| Alpha 6 | Splitters, corruption, survival and world generation |

Alpha 6 marks the end of the initial alpha development cycle. Future updates explore electricity, advanced industries, research and additional survival mechanics.

## AI Usage

My main goal to build this game was to go further deep down in C++. AI was used for planning, explain programming concept, reviewing code, debugging, and helping with documentation and details.

---

Made by [Abhinav](https://github.com/abhinav67898) for Hack Club's Taiyaki. 