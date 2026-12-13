#ifndef SCENE_ARENA_H
#define SCENE_ARENA_H

#include <stddef.h>

// Bump allocator for scene graphs. Reset on each scene change so
// repeated new/delete cannot fragment the system heap.
namespace SceneArena {

constexpr size_t kSize = 2048;

void reset();
void begin();
void end();
void *alloc(size_t size);
bool contains(const void *ptr);
bool isActive();

struct Guard {
	Guard() {
		begin();
	}
	~Guard() {
		end();
	}
};

} // namespace SceneArena

#endif