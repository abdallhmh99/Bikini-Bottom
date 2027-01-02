#pragma once
#include "Common/Model.h"

// نفحص حدود العائق أفقياً. تحدد كل منطقة الارتفاع الذي يسمح بالمرور فوقه.
bool hitsBox(float dx, float dz, float halfWidth, float halfDepth);
bool hitsCylinder(float dx, float dz, float radius);

bool touchesMesh(const std::vector<Triangle>& mesh, Point3 point);
bool hitsMeshVertical(const std::vector<Triangle>& mesh, Point3 eye, float bottom);

bool blockedByWorld(float x, float y, float z);
float orbitClearance(float x, float z);
