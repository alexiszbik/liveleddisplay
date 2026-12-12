#ifndef SCENE_LOADER_H
#define SCENE_LOADER_H

#include <Arduino.h>
#include "Scene.h"

bool isMappedScene(byte sceneNumber);
Scene* loadScene(byte sceneNumber);

#endif