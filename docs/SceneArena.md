# SceneArena

## Purpose

On the Arduino Zero, RAM is limited (~32 KB). Each visual change roughly does:

`delete` the old scene → `new` the next one (often a palette, sometimes arrays, etc.).

With the **system heap** (`malloc` / `free`), after dozens of swaps the heap **fragments**: free RAM exists in small pieces, but there is no longer one **contiguous** block large enough for the next scene → `new` fails → no scene → black screen.

**SceneArena** avoids that for everything allocated **while loading a scene**.

## In one sentence

It is a **fixed 2 KB buffer** where allocations (`new`) are stacked. On each scene change, the **offset is reset to zero**: scene-related fragmentation does not accumulate over many stress-test loops.

It is not a global allocator for the whole firmware—only for the window where a scene is being built.

## How it is wired

```mermaid
sequenceDiagram
  participant Main as applySceneChange
  participant Guard as SceneArena_Guard
  participant Arena as buffer_2Ko
  participant Heap as malloc_normal

  Main->>Guard: begin reset counter
  Main->>Arena: new BigVu Palette etc
  Note over Arena: operator new routes here
  Main->>Guard: end arena inactive
  Main->>Main: delete previous scene pointer
  Note over Arena: delete on arena block is no-op
```

In `main.cpp`, for example:

```cpp
Scene* next;
{
  SceneArena::Guard arena;   // begin() on construct, end() on scope exit
  next = loadScene(...);     // all news inside go to the arena
}
delete scene;
scene = next;
```

`SceneArena.cpp` overrides global **`operator new` / `delete`**:

- If the arena is **active** → `new` uses a slot in `storage[2048]`.
- Otherwise → normal `malloc` (boot, Adafruit internals, etc.).
- `delete` on a pointer **inside** the arena → no-op (memory is reused on the next `begin()` / `reset()`).

## Typical lifecycle

1. **Scene change**: `delete scene` (old scene was often allocated in the arena from the previous load—the `delete` does not free the arena; that is intentional).
2. **`SceneArena::Guard`**: `reset()` → the 2 KB region is empty for the next load.
3. **`loadScene(5)`**: `new FlashingSign`, `new Palette`, etc. stack in the arena.
4. End of `Guard` scope → arena inactive; later `new` calls use the normal heap again.

On the next change, the same 2 KB is **rewritten** instead of leaving holes in the system heap.

## Limits

| Topic | Detail |
|--------|--------|
| **Size** | `kSize = 2048`: scene object plus palettes must fit; otherwise `alloc` returns `nullptr`. |
| **No per-object free** | Arena blocks are not individually freed; only a full reset matters. |
| **Scope** | Meant for graphs built in `loadScene`; other code may still use `malloc`. |

## Why it was added

The “delete before new” fix reduced the **peak** (two scenes at once), but stress test still performed hundreds of system-heap allocations. Some visuals also used heap `String` per frame (fixed separately). **SceneArena** keeps disposable scene memory in a region that is **cleared in one step** on every MIDI scene number change.

**Summary:** a small **dedicated parking lot for scene graphs**, cleared on each change, so stress test can loop 0→127 without destroying the rest of the firmware heap.

## Source files

- [`src/SceneArena.h`](../src/SceneArena.h)
- [`src/SceneArena.cpp`](../src/SceneArena.cpp)
- Used from [`src/main.cpp`](../src/main.cpp) in `setup` and `applySceneChange`.

## Scene loading (every MIDI number)

[`loadScene`](../src/SceneLoader.cpp) always returns a scene: unknown numbers use `createDefaultScene()` (`SquareDrops` + rainbow palette) in the `default` case. Stress test steps through 0–127 and reloads on every step, including those default slots (often the same visual, but a full swap each time).