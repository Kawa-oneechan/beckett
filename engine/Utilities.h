#pragma once
#include <vector>
#include <functional>
#include <glm/glm.hpp>
#include <json5pp.hpp>
#include "Tickable.h"
#include "Types.h"

//Takes a screenshot, saving as a timestamped PNG.
extern void Screenshot();

//Moves a value towards a target.
float MoveTowards(float current, float target, float max);
//Moves a point towards a target.
glm::vec2 MoveTowards(glm::vec2 current, glm::vec2 target, float max);
//Moves a point towards a target.
glm::vec3 MoveTowards(glm::vec3 current, glm::vec3 target, float max);
//Returns the smallest difference between two angles.
float Angle(float current, float target);
//Returns the smallest angle between two points.
float Angle(glm::vec2 from, glm::vec2 to);
//Returns the smallest angle between two points.
float Angle(glm::vec3 from, glm::vec3 to);
//Like MoveTowards but handles full circle wrapping.
float MoveTowardsAngle(float current, float target, float max);

//Displays a multi-threaded loading screen with a progress bar, optionally over a cinematic file.
//If no cinematic file is specified, a bouncing loading.png is used.
extern void ThreadedLoader(std::function<void(float*)> loader, const std::string& cinematicFile = "");

#define arraysize(A) (sizeof(A) / sizeof((A)[0]))
#define sizeof_member(T, M) sizeof(((T *)0)->M)
