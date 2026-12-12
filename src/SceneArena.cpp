#include "SceneArena.h"

#include <stdint.h>
#include <stdlib.h>

namespace SceneArena {

namespace {

alignas(8) uint8_t storage[kSize];
size_t used = 0;
bool active = false;

}  // namespace

void reset() { used = 0; }

void begin() {
  reset();
  active = true;
}

void end() { active = false; }

bool isActive() { return active; }

bool contains(const void* ptr) {
  const uint8_t* p = static_cast<const uint8_t*>(ptr);
  return p >= storage && p < storage + kSize;
}

void* alloc(size_t size) {
  const size_t align = 8;
  size_t aligned = (used + (align - 1)) & ~(align - 1);
  if (size > kSize || aligned > kSize - size) {
    return nullptr;
  }
  used = aligned + size;
  return storage + aligned;
}

}  // namespace SceneArena

void* operator new(size_t size) {
  if (SceneArena::isActive()) {
    if (void* ptr = SceneArena::alloc(size)) {
      return ptr;
    }
  }
  return malloc(size);
}

void* operator new[](size_t size) { return operator new(size); }

void operator delete(void* ptr) noexcept {
  if (ptr == nullptr || SceneArena::contains(ptr)) {
    return;
  }
  free(ptr);
}

void operator delete[](void* ptr) noexcept { operator delete(ptr); }

void operator delete(void* ptr, size_t) noexcept { operator delete(ptr); }

void operator delete[](void* ptr, size_t) noexcept { operator delete(ptr); }