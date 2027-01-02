#pragma once

// الألوان بالترتيب الأحمر والأخضر والأزرق.
struct Color { unsigned char r, g, b; };
constexpr Color navy{31,73,98}, aqua{27,190,186}, cream{255,240,192};
constexpr Color red{245,70,80}, gold{255,178,36}, blue{55,145,231};
constexpr Color honey{197,141,82}, dark{91,47,35};
constexpr Color seats[] = {red, gold, aqua, blue};

void block(float x,float y,float z,float w,float h,float d,Color color);
void ball(float x,float y,float z,float radius,Color color);
void pole(float x,float y,float z,float radius,float height,Color color);
