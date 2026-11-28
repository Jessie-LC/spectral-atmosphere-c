#if !defined _VECTOR4_MATH
#define _VECTOR4_MATH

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

typedef struct FloatVector4_32Bit {
    float val[4];
} fvec4_32_t;

typedef struct FloatMatrix4x4_32Bit {
    float val[4*4];
} fmat4x4_32_t;

static inline fmat4x4_32_t SetFMat4x4_s32(float s) {
    fmat4x4_32_t matrix;

    matrix.val[0+4*0] = s;
    matrix.val[1+4*0] = 0.0f;
    matrix.val[2+4*0] = 0.0f;
    matrix.val[3+4*0] = 0.0f;

    matrix.val[0+4*1] = 0.0f;
    matrix.val[1+4*1] = s;
    matrix.val[2+4*1] = 0.0f;
    matrix.val[3+4*1] = 0.0f;

    matrix.val[0+4*2] = 0.0f;
    matrix.val[1+4*2] = 0.0f;
    matrix.val[2+4*2] = s;
    matrix.val[3+4*2] = 0.0f;

    matrix.val[0+4*3] = 0.0f;
    matrix.val[1+4*3] = 0.0f;
    matrix.val[2+4*3] = 0.0f;
    matrix.val[3+4*3] = s;

    return matrix;
}
static inline fmat4x4_32_t SetFMat4x4_m32(
    float m00, float m10, float m20, float m30,
    float m01, float m11, float m21, float m31,
    float m02, float m12, float m22, float m32,
    float m03, float m13, float m23, float m33
) {
    fmat4x4_32_t matrix;

    matrix.val[0+4*0] = m00;
    matrix.val[1+4*0] = m01;
    matrix.val[2+4*0] = m02;
    matrix.val[3+4*0] = m03;

    matrix.val[0+4*1] = m10;
    matrix.val[1+4*1] = m11;
    matrix.val[2+4*1] = m12;
    matrix.val[3+4*1] = m13;

    matrix.val[0+4*2] = m20;
    matrix.val[1+4*2] = m21;
    matrix.val[2+4*2] = m22;
    matrix.val[3+4*2] = m23;

    matrix.val[0+4*3] = m30;
    matrix.val[1+4*3] = m31;
    matrix.val[2+4*3] = m32;
    matrix.val[3+4*3] = m33;

    return matrix;
}

static inline fvec4_32_t SetFVec4_s32(float s) {
    fvec4_32_t vector;
    vector.val[0] = s;
    vector.val[1] = s;
    vector.val[2] = s;
    vector.val[3] = s;
    return vector;
}
static inline fvec4_32_t SetFVec4_v32(
    float s1, 
    float s2, 
    float s3, 
    float s4 
) {
    fvec4_32_t vector;
    vector.val[0] = s1;
    vector.val[1] = s2;
    vector.val[2] = s3;
    vector.val[3] = s4;
    return vector;
}
static inline fvec4_32_t Vec4Op_Invert(const fvec4_32_t vec) {
    fvec4_32_t result;

    result.val[0] = -vec.val[0];
    result.val[1] = -vec.val[1];
    result.val[2] = -vec.val[2];
    result.val[3] = -vec.val[3];

    return result;
}

static inline fvec4_32_t Vec4Op_SubV(const fvec4_32_t lhs, const fvec4_32_t rhs) {
    fvec4_32_t result;

    result.val[0] = lhs.val[0] - rhs.val[0];
    result.val[1] = lhs.val[1] - rhs.val[1];
    result.val[2] = lhs.val[2] - rhs.val[2];
    result.val[3] = lhs.val[3] - rhs.val[3];

    return result;
}
static inline fvec4_32_t Vec4Op_AddV(const fvec4_32_t lhs, const fvec4_32_t rhs) {
    fvec4_32_t result;

    result.val[0] = lhs.val[0] + rhs.val[0];
    result.val[1] = lhs.val[1] + rhs.val[1];
    result.val[2] = lhs.val[2] + rhs.val[2];
    result.val[3] = lhs.val[3] + rhs.val[3];

    return result;
}
static inline fvec4_32_t Vec4Op_MulV(const fvec4_32_t lhs, const fvec4_32_t rhs) {
    fvec4_32_t result;

    result.val[0] = lhs.val[0] * rhs.val[0];
    result.val[1] = lhs.val[1] * rhs.val[1];
    result.val[2] = lhs.val[2] * rhs.val[2];
    result.val[3] = lhs.val[3] * rhs.val[3];

    return result;
}
static inline fvec4_32_t Vec4Op_DivV(const fvec4_32_t lhs, const fvec4_32_t rhs) {
    fvec4_32_t result;

    result.val[0] = lhs.val[0] / rhs.val[0];
    result.val[1] = lhs.val[1] / rhs.val[1];
    result.val[2] = lhs.val[2] / rhs.val[2];
    result.val[3] = lhs.val[3] / rhs.val[3];

    return result;
}

static inline fvec4_32_t Vec4Op_SubS(const fvec4_32_t lhs, const float rhs) {
    fvec4_32_t result;

    result.val[0] = lhs.val[0] - rhs;
    result.val[1] = lhs.val[1] - rhs;
    result.val[2] = lhs.val[2] - rhs;
    result.val[3] = lhs.val[3] - rhs;

    return result;
}
static inline fvec4_32_t Vec4Op_AddS(const fvec4_32_t lhs, const float rhs) {
    fvec4_32_t result;

    result.val[0] = lhs.val[0] + rhs;
    result.val[1] = lhs.val[1] + rhs;
    result.val[2] = lhs.val[2] + rhs;
    result.val[3] = lhs.val[3] + rhs;

    return result;
}
static inline fvec4_32_t Vec4Op_MulS(const fvec4_32_t lhs, const float rhs) {
    fvec4_32_t result;

    result.val[0] = lhs.val[0] * rhs;
    result.val[1] = lhs.val[1] * rhs;
    result.val[2] = lhs.val[2] * rhs;
    result.val[3] = lhs.val[3] * rhs;

    return result;
}
static inline fvec4_32_t Vec4Op_DivS(const fvec4_32_t lhs, const float rhs) {
    fvec4_32_t result;

    result.val[0] = lhs.val[0] / rhs;
    result.val[1] = lhs.val[1] / rhs;
    result.val[2] = lhs.val[2] / rhs;
    result.val[3] = lhs.val[3] / rhs;

    return result;
}

fvec4_32_t Vec4Op_MMulV(const fmat4x4_32_t lhs, const fvec4_32_t rhs) {
    fvec4_32_t result = SetFVec4_s32(0.0f);

    result.val[0u] += lhs.val[0u+4u*0u] * rhs.val[0u];
    result.val[1u] += lhs.val[0u+4u*1u] * rhs.val[0u];
    result.val[2u] += lhs.val[0u+4u*2u] * rhs.val[0u];
    result.val[3u] += lhs.val[0u+4u*3u] * rhs.val[0u];

    result.val[0u] += lhs.val[1u+4u*0u] * rhs.val[1u];
    result.val[1u] += lhs.val[1u+4u*1u] * rhs.val[1u];
    result.val[2u] += lhs.val[1u+4u*2u] * rhs.val[1u];
    result.val[3u] += lhs.val[1u+4u*3u] * rhs.val[1u];

    result.val[0u] += lhs.val[2u+4u*0u] * rhs.val[2u];
    result.val[1u] += lhs.val[2u+4u*1u] * rhs.val[2u];
    result.val[2u] += lhs.val[2u+4u*2u] * rhs.val[2u];
    result.val[3u] += lhs.val[2u+4u*3u] * rhs.val[2u];

    result.val[0u] += lhs.val[3u+4u*0u] * rhs.val[3u];
    result.val[1u] += lhs.val[3u+4u*1u] * rhs.val[3u];
    result.val[2u] += lhs.val[3u+4u*2u] * rhs.val[3u];
    result.val[3u] += lhs.val[3u+4u*3u] * rhs.val[3u];

    return result;
}

fmat4x4_32_t Mat4x4Op_SubM(const fmat4x4_32_t lhs, const fmat4x4_32_t rhs) {
    fmat4x4_32_t result;
    for(int32_t i = 0; i < 4; ++i) {
        for(int32_t j = 0; j < 4; ++j) {
            result.val[j + 4 * i] = lhs.val[j + 4 * i] - rhs.val[j + 4 * i];
        }
    }

    return result;
}
fmat4x4_32_t Mat4x4Op_AddM(const fmat4x4_32_t lhs, const fmat4x4_32_t rhs) {
    fmat4x4_32_t result;
    for(int32_t i = 0; i < 4; ++i) {
        for(int32_t j = 0; j < 4; ++j) {
            result.val[j + 4 * i] = lhs.val[j + 4 * i] + rhs.val[j + 4 * i];
        }
    }

    return result;
}
fmat4x4_32_t Mat4x4Op_MulM(const fmat4x4_32_t lhs, const fmat4x4_32_t rhs) {
    fmat4x4_32_t result = SetFMat4x4_s32(0.0f);
    for(int32_t i = 0; i < 4; ++i) {
        for(int32_t j = 0; j < 4; ++j) {
            for(int32_t k = 0; k < 4; ++k) {
                result.val[i + 4 * j] += lhs.val[i + 4 * k] * rhs.val[k + 4 * j];
            }
        }
    }

    return result;
}
fmat4x4_32_t Mat4x4Op_MulS(const fmat4x4_32_t lhs, const float rhs) {
    fmat4x4_32_t result;
    for(int32_t i = 0; i < 4; ++i) {
        for(int32_t j = 0; j < 4; ++j) {
            result.val[i + 4 * j] = lhs.val[i+4*j] * rhs;
        }
    }

    return result;
}

static inline bool Vec4Op_VecEqual(const fvec4_32_t lhs, const fvec4_32_t rhs) {
    if (
        lhs.val[0] != rhs.val[0] || 
        lhs.val[1] != rhs.val[1] || 
        lhs.val[2] != rhs.val[2] || 
        lhs.val[3] != rhs.val[3]
    ) {
        return false;
    }
    return true;
}
static inline bool Vec4Op_VecNotEqual(const fvec4_32_t lhs, const fvec4_32_t rhs) {
    if (Vec4Op_VecEqual(lhs, rhs)) {
        return false;
    }
    return true;
}
static inline bool Vec4Op_VecGreaterThan(const fvec4_32_t lhs, const fvec4_32_t rhs) {
    if (
        lhs.val[0] > rhs.val[0] &&
        lhs.val[1] > rhs.val[1] &&
        lhs.val[2] > rhs.val[2] &&
        lhs.val[3] > rhs.val[3]
    ) {
        return true;
    }
    return false;
}
static inline bool Vec4Op_LessThan(const fvec4_32_t lhs, const fvec4_32_t rhs) {
    if (
        lhs.val[0] < rhs.val[0] &&
        lhs.val[1] < rhs.val[1] &&
        lhs.val[2] < rhs.val[2] &&
        lhs.val[3] < rhs.val[3]
    ) {
        return true;
    }
    return false;
}
static inline bool Vec4Op_VecGreaterThanOrEqual(const fvec4_32_t lhs, const fvec4_32_t rhs) {
    if (
        lhs.val[0] >= rhs.val[0] &&
        lhs.val[1] >= rhs.val[1] &&
        lhs.val[2] >= rhs.val[2] &&
        lhs.val[3] >= rhs.val[3]
    ) {
        return true;
    }
    return false;
}
static inline bool Vec4Op_LessThanOrEqual(const fvec4_32_t lhs, const fvec4_32_t rhs) {
    if (
        lhs.val[0] <= rhs.val[0] &&
        lhs.val[1] <= rhs.val[1] &&
        lhs.val[2] <= rhs.val[2] &&
        lhs.val[3] <= rhs.val[3]
    ) {
        return true;
    }
    return false;
}

static inline fmat4x4_32_t OrthographicProjection_Complete(
    float right,
    float left,
    float near,
    float far,
    float top,
    float bottom
) {
    float M00 = ( 2.0f / (right-left));
    float M11 = ( 2.0f / (top-bottom));
    float M22 = (-2.0f / (far-near));
    float M30 = -((right+left) / (right-left));
    float M31 = -((top+bottom) / (top-bottom));
    float M32 = -((far+near) / (far-near));

    fmat4x4_32_t matrix = {
         M00, 0.0f, 0.0f,  M30,
        0.0f,  M11, 0.0f,  M31,
        0.0f, 0.0f,  M22,  M32,
        0.0f, 0.0f, 0.0f, 1.0f 
    };

    return matrix;
}

static inline fmat4x4_32_t OrthographicProjection(
    float resolution[2],
    float scale,
    float near,
    float far
) {
    float aspect = resolution[0] / resolution[1];
    float right = scale * aspect;
    float left = -right;
    float top = scale;
    float bottom = -top;

    return OrthographicProjection_Complete(
        right,
        left,
        near,
        far,
        top,
        bottom
    );
}

static inline fmat4x4_32_t PerspectiveProjection_Complete(
    float right,
    float left,
    float near,
    float far,
    float top,
    float bottom
) {
    float M00 = (2.0f * near) / (right - left);
    float M02 = (right + left) / (right - left);
    float M11 = (2.0f * near) / (top - bottom);
    float M12 = (top + bottom) / (top - bottom);
    float M22 = -(far + near) / (far - near);
    float M23 = -(far * near) / (far - near);

    fmat4x4_32_t matrix = {
         M00, 0.0f, 0.0f,  0.0f,
        0.0f,  M11, 0.0f,  0.0f,
         M02,  M12,  M22, -1.0f,
        0.0f, 0.0f,  M23,  0.0f
    };

    return matrix;
}

static inline fmat4x4_32_t PerspectiveProjection(
    float resolution[2],
    float FoV,
    float near,
    float far
) {
    float aspect = resolution[0] / resolution[1];
    float tangent = tan((FoV * PI_F) / 180.0f);
    float right = near * tangent;
    float left = -right;
    float top = right / aspect;
    float bottom = -top;

    return PerspectiveProjection_Complete(
        right,
        left,
        near,
        far,
        top,
        bottom
    );
}

#endif
