#pragma once

#include <SDL2/SDL.h>
#include <cmath>

// Vector2 utility class for 2D positions and calculations
struct Vector2 {
    float x, y;
    
    Vector2() : x(0), y(0) {}
    Vector2(float x, float y) : x(x), y(y) {}
    
    Vector2 operator+(const Vector2& other) const {
        return Vector2(x + other.x, y + other.y);
    }
    
    Vector2 operator-(const Vector2& other) const {
        return Vector2(x - other.x, y - other.y);
    }
    
    Vector2 operator*(float scalar) const {
        return Vector2(x * scalar, y * scalar);
    }
    
    float Length() const {
        return sqrt(x * x + y * y);
    }
    
    Vector2 Normalized() const {
        float len = Length();
        if (len > 0) {
            return Vector2(x / len, y / len);
        }
        return Vector2(0, 0);
    }
    
    static float Distance(const Vector2& a, const Vector2& b) {
        return (b - a).Length();
    }
};

// Color utility
struct Color {
    Uint8 r, g, b, a;
    
    Color(Uint8 r = 255, Uint8 g = 255, Uint8 b = 255, Uint8 a = 255)
        : r(r), g(g), b(b), a(a) {}
    
    SDL_Color ToSDL() const {
        return {r, g, b, a};
    }
};

// Common color constants
namespace Colors {
    const Color WHITE(255, 255, 255);
    const Color BLACK(0, 0, 0);
    const Color RED(255, 0, 0);
    const Color GREEN(0, 255, 0);
    const Color BLUE(0, 0, 255);
    const Color YELLOW(255, 255, 0);
    const Color TRANSPARENT(0, 0, 0, 0);
}

// Utility functions
namespace Utils {
    // Rectangle collision detection
    bool RectsOverlap(const SDL_Rect& a, const SDL_Rect& b);
    
    // Point in rectangle check
    bool PointInRect(int x, int y, const SDL_Rect& rect);
    
    // Clamp value between min and max
    template<typename T>
    T Clamp(T value, T min, T max) {
        if (value < min) return min;
        if (value > max) return max;
        return value;
    }
    
    // Linear interpolation
    float Lerp(float a, float b, float t);
    
    // Random number generation
    int RandomInt(int min, int max);
    float RandomFloat(float min, float max);
}

// Game constants
namespace GameConstants {
    const int TILE_SIZE = 32;
    const float FRAME_TIME = 1.0f / 60.0f; // 60 FPS target
}

enum class Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};