#if !defined _VECTOR2_MATH
#define _VECTOR2_MATH

/*
MIT License

Copyright (c) 2026 Jessie-LC

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#include <stdint.h>
#include <math.h>

#include "constants.h"

typedef struct FloatVector2_32Bit {
    float val[2];
} fvec2_32_t;

typedef struct FloatMatrix2x2_32Bit {
    float val[2*2];
} fmat2x2_32_t;

static inline fmat2x2_32_t SetFMat2x2_s32(float s) {
    fmat2x2_32_t matrix;

    matrix.val[0+2*0] = s;
    matrix.val[1+2*0] = 0.0f;

    matrix.val[0+2*1] = 0.0f;
    matrix.val[1+2*1] = s;

    return matrix;
}
static inline fmat2x2_32_t SetFMat2x2_m32(
    float m00, float m10,
    float m01, float m11  
) {
    fmat2x2_32_t matrix;

    matrix.val[0+2*0] = m00;
    matrix.val[1+2*0] = m01;

    matrix.val[0+2*1] = m10;
    matrix.val[1+2*1] = m11;

    return matrix;
}

static inline fvec2_32_t SetFVec2_s32(float s) {
    fvec2_32_t vector;
    vector.val[0] = s;
    vector.val[1] = s;
    return vector;
}
static inline fvec2_32_t SetFVec2_v32(
    float s1, 
    float s2   
) {
    fvec2_32_t vector;
    vector.val[0] = s1;
    vector.val[1] = s2;
    return vector;
}
static inline fvec2_32_t Vec2Op_Invert(const fvec2_32_t vec) {
    fvec2_32_t result;

    result.val[0] = -vec.val[0];
    result.val[1] = -vec.val[1];

    return result;
}

static inline fvec2_32_t Vec2Op_SubV(const fvec2_32_t lhs, const fvec2_32_t rhs) {
    fvec2_32_t result;

    result.val[0] = lhs.val[0] - rhs.val[0];
    result.val[1] = lhs.val[1] - rhs.val[1];

    return result;
}
static inline fvec2_32_t Vec2Op_AddV(const fvec2_32_t lhs, const fvec2_32_t rhs) {
    fvec2_32_t result;

    result.val[0] = lhs.val[0] + rhs.val[0];
    result.val[1] = lhs.val[1] + rhs.val[1];

    return result;
}
static inline fvec2_32_t Vec2Op_MulV(const fvec2_32_t lhs, const fvec2_32_t rhs) {
    fvec2_32_t result;

    result.val[0] = lhs.val[0] * rhs.val[0];
    result.val[1] = lhs.val[1] * rhs.val[1];

    return result;
}
static inline fvec2_32_t Vec2Op_DivV(const fvec2_32_t lhs, const fvec2_32_t rhs) {
    fvec2_32_t result;

    result.val[0] = lhs.val[0] / rhs.val[0];
    result.val[1] = lhs.val[1] / rhs.val[1];

    return result;
}

static inline fvec2_32_t Vec2Op_SubS(const fvec2_32_t lhs, const float rhs) {
    fvec2_32_t result;

    result.val[0] = lhs.val[0] - rhs;
    result.val[1] = lhs.val[1] - rhs;

    return result;
}
static inline fvec2_32_t Vec2Op_AddS(const fvec2_32_t lhs, const float rhs) {
    fvec2_32_t result;

    result.val[0] = lhs.val[0] + rhs;
    result.val[1] = lhs.val[1] + rhs;

    return result;
}
static inline fvec2_32_t Vec2Op_MulS(const fvec2_32_t lhs, const float rhs) {
    fvec2_32_t result;

    result.val[0] = lhs.val[0] * rhs;
    result.val[1] = lhs.val[1] * rhs;

    return result;
}
static inline fvec2_32_t Vec2Op_DivS(const fvec2_32_t lhs, const float rhs) {
    fvec2_32_t result;

    result.val[0] = lhs.val[0] / rhs;
    result.val[1] = lhs.val[1] / rhs;

    return result;
}

fvec2_32_t Vec2Op_MMulV(const fmat2x2_32_t lhs, const fvec2_32_t rhs) {
    fvec2_32_t result = SetFVec2_s32(0.0f);

    result.val[0u] += lhs.val[0u+4u*0u] * rhs.val[0u];
    result.val[1u] += lhs.val[0u+4u*1u] * rhs.val[0u];

    result.val[0u] += lhs.val[1u+4u*0u] * rhs.val[1u];
    result.val[1u] += lhs.val[1u+4u*1u] * rhs.val[1u];

    return result;
}

fmat2x2_32_t Mat2x2Op_SubM(const fmat2x2_32_t lhs, const fmat2x2_32_t rhs) {
    fmat2x2_32_t result;
    for(int32_t i = 0; i < 2; ++i) {
        for(int32_t j = 0; j < 2; ++j) {
            result.val[j + 2 * i] = lhs.val[j + 2 * i] - rhs.val[j + 2 * i];
        }
    }

    return result;
}
fmat2x2_32_t Mat2x2Op_AddM(const fmat2x2_32_t lhs, const fmat2x2_32_t rhs) {
    fmat2x2_32_t result;
    for(int32_t i = 0; i < 2; ++i) {
        for(int32_t j = 0; j < 2; ++j) {
            result.val[j + 2 * i] = lhs.val[j + 2 * i] + rhs.val[j + 2 * i];
        }
    }

    return result;
}
fmat2x2_32_t Mat2x2Op_MulM(const fmat2x2_32_t lhs, const fmat2x2_32_t rhs) {
    fmat2x2_32_t result = SetFMat2x2_s32(0.0f);
    for(int32_t i = 0; i < 2; ++i) {
        for(int32_t j = 0; j < 2; ++j) {
            for(int32_t k = 0; k < 2; ++k) {
                result.val[i + 2 * j] += lhs.val[i + 2 * k] * rhs.val[k + 2 * j];
            }
        }
    }

    return result;
}
fmat2x2_32_t Mat2Op_MulS(const fmat2x2_32_t lhs, const float rhs) {
    fmat2x2_32_t result;
    for(int32_t i = 0; i < 2; ++i) {
        for(int32_t j = 0; j < 2; ++j) {
            result.val[i + 2 * j] = lhs.val[i+2*j] * rhs;
        }
    }

    return result;
}

static inline bool Vec2Op_VecEqual(const fvec2_32_t lhs, const fvec2_32_t rhs) {
    if (
        lhs.val[0] != rhs.val[0] || 
        lhs.val[1] != rhs.val[1]
    ) {
        return false;
    }
    return true;
}
static inline bool Vec2Op_VecNotEqual(const fvec2_32_t lhs, const fvec2_32_t rhs) {
    if (Vec2Op_VecEqual(lhs, rhs)) {
        return false;
    }
    return true;
}
static inline bool Vec2Op_VecGreaterThan(const fvec2_32_t lhs, const fvec2_32_t rhs) {
    if (
        lhs.val[0] > rhs.val[0] &&
        lhs.val[1] > rhs.val[1]
    ) {
        return true;
    }
    return false;
}
static inline bool Vec2Op_LessThan(const fvec2_32_t lhs, const fvec2_32_t rhs) {
    if (
        lhs.val[0] < rhs.val[0] &&
        lhs.val[1] < rhs.val[1]
    ) {
        return true;
    }
    return false;
}
static inline bool Vec2Op_VecGreaterThanOrEqual(const fvec2_32_t lhs, const fvec2_32_t rhs) {
    if (
        lhs.val[0] >= rhs.val[0] &&
        lhs.val[1] >= rhs.val[1]
    ) {
        return true;
    }
    return false;
}
static inline bool Vec2Op_LessThanOrEqual(const fvec2_32_t lhs, const fvec2_32_t rhs) {
    if (
        lhs.val[0] <= rhs.val[0] &&
        lhs.val[1] <= rhs.val[1]
    ) {
        return true;
    }
    return false;
}

#endif
