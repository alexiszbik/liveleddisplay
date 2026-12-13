#ifndef SCENE_LOADER_H
#define SCENE_LOADER_H

#include <Arduino.h>
#include "Scene.h"

Scene* createDefaultScene();
Scene* loadScene(byte sceneNumber);

#endif