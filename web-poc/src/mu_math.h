// Matemática do cliente, portada de zSources/ClientDLL/MathOptimizer.cpp e ModelAnimation.cpp.
// Única mudança: as chamadas ao main.exe (MAIN_SINF, MAIN_COSF, MAIN_ACOSF) viraram a <cmath>.
#pragma once
#include <cmath>

namespace mu {

using Mat34 = float[3][4];

inline void AngleMatrix(const float* a, float M[3][4]) {
    const float k = 0.01745329238474369f;
    float sy = std::sin(a[2] * k), cy = std::cos(a[2] * k);
    float sp = std::sin(a[1] * k), cp = std::cos(a[1] * k);
    float sr = std::sin(a[0] * k), cr = std::cos(a[0] * k);
    M[0][0] = cp * cy; M[1][0] = cp * sy; M[2][0] = -sp;
    float srsp = sr * sp;
    M[0][1] = srsp * cy - cr * sy; M[1][1] = srsp * sy + cr * cy; M[2][1] = sr * cp;
    float crsp = cr * sp;
    M[0][2] = crsp * cy + sy * sr; M[1][2] = crsp * sy - sr * cy; M[2][2] = cr * cp;
    M[0][3] = M[1][3] = M[2][3] = 0.0f;
}

inline void ConcatTransforms(const float L[3][4], const float R[3][4], float O[3][4]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) O[i][j] = (L[i][1] * R[1][j] + L[i][0] * R[0][j]) + L[i][2] * R[2][j];
        O[i][3] = ((L[i][1] * R[1][3] + L[i][0] * R[0][3]) + L[i][2] * R[2][3]) + L[i][3];
    }
}

// MAIN_ANGLE_QUATERNION (0x00A707C4) não tem fonte no repositório. Esta é a conversão padrão
// de ângulos em radianos (ordem Z*Y*X), a mesma convenção de AngleMatrix acima.
inline void AngleQuaternion(const float* a, float* q) {
    float sy = std::sin(a[2] * .5f), cy = std::cos(a[2] * .5f);
    float sp = std::sin(a[1] * .5f), cp = std::cos(a[1] * .5f);
    float sr = std::sin(a[0] * .5f), cr = std::cos(a[0] * .5f);
    q[0] = sr * cp * cy - cr * sp * sy;
    q[1] = cr * sp * cy + sr * cp * sy;
    q[2] = cr * cp * sy - sr * sp * cy;
    q[3] = cr * cp * cy + sr * sp * sy;
}

// Altera Q quando a orientação oposta é o arco mais curto, como o original.
inline void QuaternionSlerp(const float* P, float* Q, float blend, float* out) {
    float dif = 0, sum = 0;
    for (int i = 0; i < 4; i++) { float d = P[i] - Q[i], s = P[i] + Q[i]; dif += d * d; sum += s * s; }
    if (dif > sum) for (int i = 0; i < 4; i++) Q[i] = -Q[i];
    float c = ((P[1] * Q[1] + P[0] * Q[0]) + P[2] * Q[2]) + P[3] * Q[3];
    double prior = 1.0 - (double)blend;
    float a, b = blend;
    if (1.0 + (double)c > 0.00000001) {
        if (1.0 - (double)c > 0.00000001) {
            float ang = std::acos(c), s = std::sin(ang);
            a = std::sin((float)((double)ang * prior)) / s;
            b = std::sin(ang * blend) / s;
        } else a = (float)prior;
        for (int i = 0; i < 4; i++) out[i] = a * P[i] + b * Q[i];
    } else {
        out[0] = -P[1]; out[1] = P[0]; out[2] = -P[3]; out[3] = P[2];
        a = std::sin((float)((prior * 0.5) * 3.1415927410125732));
        b = std::sin((float)(((double)blend * 0.5) * 3.1415927410125732));
        for (int i = 0; i < 3; i++) out[i] = a * P[i] + b * out[i];
    }
}

inline void QuaternionMatrix(const float* q, float M[3][4]) {
    double x = q[0], y = q[1], z = q[2], w = q[3];
    double xx = 2 * x * x, yy = 2 * y * y, zz = 2 * z * z, xy = 2 * x * y, xz = 2 * x * z,
           yz = 2 * y * z, xw = 2 * x * w, yw = 2 * y * w, zw = 2 * z * w;
    M[0][0] = (float)(1 - yy - zz); M[1][0] = (float)(xy + zw); M[2][0] = (float)(xz - yw);
    M[0][1] = (float)(xy - zw); M[1][1] = (float)(1 - xx - zz); M[2][1] = (float)(yz + xw);
    M[0][2] = (float)(xz + yw); M[1][2] = (float)(yz - xw); M[2][2] = (float)(1 - xx - yy);
}

} // namespace mu
