#if !defined _VECTOR3_MATH
#define _VECTOR3_MATH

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

typedef struct FloatVector3_32Bit {
    float val[3];
} fvec3_32_t;

typedef struct FloatMatrix3x3_32Bit {
    float val[3*3];
} fmat3x3_32_t;

static inline fmat3x3_32_t SetFMat3x3_s32(float s) {
    fmat3x3_32_t matrix;

    matrix.val[0+3*0] = s;
    matrix.val[1+3*0] = 0.0f;
    matrix.val[2+3*0] = 0.0f;

    matrix.val[0+3*1] = 0.0f;
    matrix.val[1+3*1] = s;
    matrix.val[2+3*1] = 0.0f;

    matrix.val[0+3*2] = 0.0f;
    matrix.val[1+3*2] = 0.0f;
    matrix.val[2+3*2] = s;

    return matrix;
}
static inline fmat3x3_32_t SetFMat3x3_m32(
    float m00, float m10, float m20,
    float m01, float m11, float m21,
    float m02, float m12, float m22 
) {
    fmat3x3_32_t matrix;

    matrix.val[0+3*0] = m00;
    matrix.val[1+3*0] = m01;
    matrix.val[2+3*0] = m02;

    matrix.val[0+3*1] = m10;
    matrix.val[1+3*1] = m11;
    matrix.val[2+3*1] = m12;

    matrix.val[0+3*2] = m20;
    matrix.val[1+3*2] = m21;
    matrix.val[2+3*2] = m22;

    return matrix;
}

static inline fvec3_32_t SetFVec3_s32(float s) {
    fvec3_32_t vector;
    vector.val[0] = s;
    vector.val[1] = s;
    vector.val[2] = s;
    return vector;
}
static inline fvec3_32_t SetFVec3_v32(
    float s1, 
    float s2, 
    float s3  
) {
    fvec3_32_t vector;
    vector.val[0] = s1;
    vector.val[1] = s2;
    vector.val[2] = s3;
    return vector;
}
static inline fvec3_32_t Vec3Op_Invert(const fvec3_32_t vec) {
    fvec3_32_t result;

    result.val[0] = -vec.val[0];
    result.val[1] = -vec.val[1];
    result.val[2] = -vec.val[2];

    return result;
}

static inline fvec3_32_t Vec3Op_SubV(const fvec3_32_t lhs, const fvec3_32_t rhs) {
    fvec3_32_t result;

    result.val[0] = lhs.val[0] - rhs.val[0];
    result.val[1] = lhs.val[1] - rhs.val[1];
    result.val[2] = lhs.val[2] - rhs.val[2];

    return result;
}
static inline fvec3_32_t Vec3Op_AddV(const fvec3_32_t lhs, const fvec3_32_t rhs) {
    fvec3_32_t result;

    result.val[0] = lhs.val[0] + rhs.val[0];
    result.val[1] = lhs.val[1] + rhs.val[1];
    result.val[2] = lhs.val[2] + rhs.val[2];

    return result;
}
static inline fvec3_32_t Vec3Op_MulV(const fvec3_32_t lhs, const fvec3_32_t rhs) {
    fvec3_32_t result;

    result.val[0] = lhs.val[0] * rhs.val[0];
    result.val[1] = lhs.val[1] * rhs.val[1];
    result.val[2] = lhs.val[2] * rhs.val[2];

    return result;
}
static inline fvec3_32_t Vec3Op_DivV(const fvec3_32_t lhs, const fvec3_32_t rhs) {
    fvec3_32_t result;

    result.val[0] = lhs.val[0] / rhs.val[0];
    result.val[1] = lhs.val[1] / rhs.val[1];
    result.val[2] = lhs.val[2] / rhs.val[2];

    return result;
}

static inline fvec3_32_t Vec3Op_SubS(const fvec3_32_t lhs, const float rhs) {
    fvec3_32_t result;

    result.val[0] = lhs.val[0] - rhs;
    result.val[1] = lhs.val[1] - rhs;
    result.val[2] = lhs.val[2] - rhs;

    return result;
}
static inline fvec3_32_t Vec3Op_AddS(const fvec3_32_t lhs, const float rhs) {
    fvec3_32_t result;

    result.val[0] = lhs.val[0] + rhs;
    result.val[1] = lhs.val[1] + rhs;
    result.val[2] = lhs.val[2] + rhs;

    return result;
}
static inline fvec3_32_t Vec3Op_MulS(const fvec3_32_t lhs, const float rhs) {
    fvec3_32_t result;

    result.val[0] = lhs.val[0] * rhs;
    result.val[1] = lhs.val[1] * rhs;
    result.val[2] = lhs.val[2] * rhs;

    return result;
}
static inline fvec3_32_t Vec3Op_DivS(const fvec3_32_t lhs, const float rhs) {
    fvec3_32_t result;

    result.val[0] = lhs.val[0] / rhs;
    result.val[1] = lhs.val[1] / rhs;
    result.val[2] = lhs.val[2] / rhs;

    return result;
}

fvec3_32_t Vec3Op_MMulV(const fmat3x3_32_t lhs, const fvec3_32_t rhs) {
    fvec3_32_t result = SetFVec3_s32(0.0f);

    result.val[0u] += lhs.val[0u+4u*0u] * rhs.val[0u];
    result.val[1u] += lhs.val[0u+4u*1u] * rhs.val[0u];
    result.val[2u] += lhs.val[0u+4u*2u] * rhs.val[0u];

    result.val[0u] += lhs.val[1u+4u*0u] * rhs.val[1u];
    result.val[1u] += lhs.val[1u+4u*1u] * rhs.val[1u];
    result.val[2u] += lhs.val[1u+4u*2u] * rhs.val[1u];

    result.val[0u] += lhs.val[2u+4u*0u] * rhs.val[2u];
    result.val[1u] += lhs.val[2u+4u*1u] * rhs.val[2u];
    result.val[2u] += lhs.val[2u+4u*2u] * rhs.val[2u];

    return result;
}

fmat3x3_32_t Mat3x3Op_SubM(const fmat3x3_32_t lhs, const fmat3x3_32_t rhs) {
    fmat3x3_32_t result;
    for(int32_t i = 0; i < 3; ++i) {
        for(int32_t j = 0; j < 3; ++j) {
            result.val[j + 3 * i] = lhs.val[j + 3 * i] - rhs.val[j + 3 * i];
        }
    }

    return result;
}
fmat3x3_32_t Mat3x3Op_AddM(const fmat3x3_32_t lhs, const fmat3x3_32_t rhs) {
    fmat3x3_32_t result;
    for(int32_t i = 0; i < 3; ++i) {
        for(int32_t j = 0; j < 3; ++j) {
            result.val[j + 3 * i] = lhs.val[j + 3 * i] + rhs.val[j + 3 * i];
        }
    }

    return result;
}
fmat3x3_32_t Mat3x3Op_MulM(const fmat3x3_32_t lhs, const fmat3x3_32_t rhs) {
    fmat3x3_32_t result = SetFMat3x3_s32(0.0f);
    for(int32_t i = 0; i < 3; ++i) {
        for(int32_t j = 0; j < 3; ++j) {
            for(int32_t k = 0; k < 3; ++k) {
                result.val[i + 3 * j] += lhs.val[i + 3 * k] * rhs.val[k + 3 * j];
            }
        }
    }

    return result;
}
fmat3x3_32_t Mat3x3Op_MulS(const fmat3x3_32_t lhs, const float rhs) {
    fmat3x3_32_t result;
    for(int32_t i = 0; i < 3; ++i) {
        for(int32_t j = 0; j < 3; ++j) {
            result.val[i + 3 * j] = lhs.val[i+3*j] * rhs;
        }
    }

    return result;
}

static inline bool Vec3Op_VecEqual(const fvec3_32_t lhs, const fvec3_32_t rhs) {
    if (
        lhs.val[0] != rhs.val[0] || 
        lhs.val[1] != rhs.val[1] || 
        lhs.val[2] != rhs.val[2]
    ) {
        return false;
    }
    return true;
}
static inline bool Vec3Op_VecNotEqual(const fvec3_32_t lhs, const fvec3_32_t rhs) {
    if (Vec3Op_VecEqual(lhs, rhs)) {
        return false;
    }
    return true;
}
static inline bool Vec3Op_VecGreaterThan(const fvec3_32_t lhs, const fvec3_32_t rhs) {
    if (
        lhs.val[0] > rhs.val[0] &&
        lhs.val[1] > rhs.val[1] &&
        lhs.val[2] > rhs.val[2]
    ) {
        return true;
    }
    return false;
}
static inline bool Vec3Op_LessThan(const fvec3_32_t lhs, const fvec3_32_t rhs) {
    if (
        lhs.val[0] < rhs.val[0] &&
        lhs.val[1] < rhs.val[1] &&
        lhs.val[2] < rhs.val[2]
    ) {
        return true;
    }
    return false;
}
static inline bool Vec3Op_VecGreaterThanOrEqual(const fvec3_32_t lhs, const fvec3_32_t rhs) {
    if (
        lhs.val[0] >= rhs.val[0] &&
        lhs.val[1] >= rhs.val[1] &&
        lhs.val[2] >= rhs.val[2]
    ) {
        return true;
    }
    return false;
}
static inline bool Vec3Op_LessThanOrEqual(const fvec3_32_t lhs, const fvec3_32_t rhs) {
    if (
        lhs.val[0] <= rhs.val[0] &&
        lhs.val[1] <= rhs.val[1] &&
        lhs.val[2] <= rhs.val[2]
    ) {
        return true;
    }
    return false;
}

#endif
