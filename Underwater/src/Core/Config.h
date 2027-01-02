#pragma once
// حدود التجول الحر بوحدات المشهد.
constexpr float WORLD_LIMIT = 65.0f;
constexpr float MAX_CAMERA_HEIGHT = 26.0f;

// نقسم الحركة السريعة إلى خطوات قصيرة ونفحص كرة صغيرة حول الزائر.
constexpr float MOVE_SUBSTEP = 0.18f;
constexpr float COLLISION_RADIUS = 0.23f;

// سرعة الدوران بالدرجات في الثانية عند استخدام لوحة المفاتيح.
constexpr float TURN_SPEED = 65.0f;
