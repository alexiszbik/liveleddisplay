#ifndef SCENE_LOADER_H
#define SCENE_LOADER_H

#include "Scene.h"
#include <Arduino.h>

Scene *createDefaultScene();
Scene *loadScene(byte sceneNumber);

#endif