#include <cmath>
#include <assert.h>
#include "Function.h"

#define M_PI 3.14159265358979323846 // M_PI が定義されていない場合に定義

#pragma region Vector3
// ベクトルの加算を計算する関数
Vector3 Add(const Vector3& v1, const Vector3& v2) {
	return { v1.x + v2.x, v1.y + v2.y, v1.z + v2.z };
}

// ベクトルの引き算を計算する関数
Vector3 Subtract(const Vector3& v1, const Vector3& v2) {
	return { v1.x - v2.x, v1.y - v2.y, v1.z - v2.z };
}

// ベクトルをスカラー倍する関数
Vector3 Multiply(float scalar, const Vector3& v) {
	return { scalar * v.x, scalar * v.y, scalar * v.z };
}

// 内積を計算する関数
float Dot(const Vector3& v1, const Vector3& v2) {
	return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

// ベクトルの長さを計算する関数
float Length(const Vector3& v) {
	return sqrtf(Dot(v, v));
}

// ベクトルを正規化する関数
Vector3 Normalize(const Vector3& v) {
	float length = Length(v);
	if (length == 0) {
		return { 0, 0, 0 };
	}
	return Multiply(1.0f / length, v);
}

//クロス積
Vector3 Cross(const Vector3& v1, const Vector3& v2) {
	Vector3 result = { v1.y * v2.z - v1.z * v2.y,v1.z * v2.x - v1.x * v2.z,v1.x * v2.y - v1.y * v2.x };
	return result;
}

// 座標変換(Matrix4x4からVector3へ)
Vector3 Transform(const Matrix4x4& matrix, const Vector3& vector) {
	Vector3 result = {};
	result.x = matrix.m[0][0] * vector.x + matrix.m[1][0] * vector.y + matrix.m[2][0] * vector.z + matrix.m[3][0];
	result.y = matrix.m[0][1] * vector.x + matrix.m[1][1] * vector.y + matrix.m[2][1] * vector.z + matrix.m[3][1];
	result.z = matrix.m[0][2] * vector.x + matrix.m[1][2] * vector.y + matrix.m[2][2] * vector.z + matrix.m[3][2];
	float w = matrix.m[0][3] * vector.x + matrix.m[1][3] * vector.y + matrix.m[2][3] * vector.z + matrix.m[3][3];
	assert(w != 0.0f);
	result.x /= w;
	result.y /= w;
	result.z /= w;
	return result;
}

// 正射影ベクトルを求める関数
Vector3 Project(const Vector3& v1, Vector3& v2) {
	Vector3 result = {};
	float dot = v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
	float length = Length(v2);
	if (length != 0) {
		result.x = (dot / static_cast<float>(pow(length, 2))) * v2.x;
		result.y = (dot / static_cast<float>(pow(length, 2))) * v2.y;
		result.z = (dot / static_cast<float>(pow(length, 2))) * v2.z;
	}
	return result;
}

// 最近接点を求める関数
Vector3 ClosestPoint(const Vector3& lineStart, const Vector3& lineEnd, const Vector3& point) {
	Vector3 lineDir = { lineEnd.x - lineStart.x, lineEnd.y - lineStart.y, lineEnd.z - lineStart.z };
	Vector3 pointToLineStart = { point.x - lineStart.x, point.y - lineStart.y, point.z - lineStart.z };
	float t = (lineDir.x * pointToLineStart.x + lineDir.y * pointToLineStart.y + lineDir.z * pointToLineStart.z) /
		(lineDir.x * lineDir.x + lineDir.y * lineDir.y + lineDir.z * lineDir.z);
	if (t < 0) {
		return { lineStart.x, lineStart.y, lineStart.z };
	} else if (t > 1) {
		return { lineEnd.x, lineEnd.y, lineEnd.z };
	} else {
		return { lineStart.x + t * lineDir.x, lineStart.y + t * lineDir.y, lineStart.z + t * lineDir.z };
	}
}

// ベクトルの長さを求める関数
Vector3 Perpendicular(const Vector3& vector) {
	if (vector.x != 0.0f || vector.y != 0.0f) {
		return { -vector.y, vector.x, 0.0f };
	}
	return { 0.0f, -vector.z, vector.y };
}

// 線形補間
Vector3 Lerp(const Vector3& v1, const Vector3& v2, const float& t) {
	return Add(Multiply(t, v1), Multiply(1.0f - t, v2));
}

// ベジエ
Vector3 Bezier(const Vector3& p0, const Vector3& p1, const Vector3& p2, const float& t) {
	Vector3 p0p1 = Lerp(p0, p1, t);
	Vector3 p1p2 = Lerp(p1, p2, t);
	return Lerp(p0p1, p1p2, t);
}

// 反発ベクトルを求める
Vector3 Reflect(const Vector3& input, const Vector3& normal) {
	return input - 2.0f * (Dot(input, normal) * normal);
}
#pragma endregion

#pragma region Matrix4x4
// 逆行列(Matrix4x4)
Matrix4x4 Inverse(const Matrix4x4& m) {
	Matrix4x4 result = { 0 };
	Matrix4x4 num = { 0 };
	float det =
		m.m[0][0] * m.m[1][1] * m.m[2][2] * m.m[3][3]//1
		+ m.m[0][0] * m.m[1][2] * m.m[2][3] * m.m[3][1]//2
		+ m.m[0][0] * m.m[1][3] * m.m[2][1] * m.m[3][2]//3
		- m.m[0][0] * m.m[1][3] * m.m[2][2] * m.m[3][1]//4
		- m.m[0][0] * m.m[1][2] * m.m[2][1] * m.m[3][3]//5
		- m.m[0][0] * m.m[1][1] * m.m[2][3] * m.m[3][2]//6
		- m.m[0][1] * m.m[1][0] * m.m[2][2] * m.m[3][3]//7
		- m.m[0][2] * m.m[1][0] * m.m[2][3] * m.m[3][1]//8
		- m.m[0][3] * m.m[1][0] * m.m[2][1] * m.m[3][2]//9
		+ m.m[0][3] * m.m[1][0] * m.m[2][2] * m.m[3][1]//10
		+ m.m[0][2] * m.m[1][0] * m.m[2][1] * m.m[3][3]//11
		+ m.m[0][1] * m.m[1][0] * m.m[2][3] * m.m[3][2]//12
		+ m.m[0][1] * m.m[1][2] * m.m[2][0] * m.m[3][3]//13
		+ m.m[0][2] * m.m[1][3] * m.m[2][0] * m.m[3][1]//14
		+ m.m[0][3] * m.m[1][1] * m.m[2][0] * m.m[3][2]//15
		- m.m[0][3] * m.m[1][2] * m.m[2][0] * m.m[3][1]//16
		- m.m[0][2] * m.m[1][1] * m.m[2][0] * m.m[3][3]//17
		- m.m[0][1] * m.m[1][3] * m.m[2][0] * m.m[3][2]//18
		- m.m[0][1] * m.m[1][2] * m.m[2][3] * m.m[3][0]//19
		- m.m[0][2] * m.m[1][3] * m.m[2][1] * m.m[3][0]//20
		- m.m[0][3] * m.m[1][1] * m.m[2][2] * m.m[3][0]//21
		+ m.m[0][3] * m.m[1][2] * m.m[2][1] * m.m[3][0]//22
		+ m.m[0][2] * m.m[1][1] * m.m[2][3] * m.m[3][0]//23
		+ m.m[0][1] * m.m[1][3] * m.m[2][2] * m.m[3][0];//24
	// 行列式が0の場合、逆行列は存在しない
	// 適切なエラーハンドリングを行う
	if (det == 0) {
		return result; // ここでは単純にゼロ行列を返す
	}

	// 逆行列の計算
	num.m[0][0] =
		m.m[1][1] * m.m[2][2] * m.m[3][3]//1
		+ m.m[1][2] * m.m[2][3] * m.m[3][1]//2
		+ m.m[1][3] * m.m[2][1] * m.m[3][2]//3
		- m.m[1][3] * m.m[2][2] * m.m[3][1]//4
		- m.m[1][2] * m.m[2][1] * m.m[3][3]//5
		- m.m[1][1] * m.m[2][3] * m.m[3][2];//6
	num.m[0][1] =
		-m.m[0][1] * m.m[2][2] * m.m[3][3]//1
		- m.m[0][2] * m.m[2][3] * m.m[3][1]//2
		- m.m[0][3] * m.m[2][1] * m.m[3][2]//3
		+ m.m[0][3] * m.m[2][2] * m.m[3][1]//4
		+ m.m[0][2] * m.m[2][1] * m.m[3][3]//5
		+ m.m[0][1] * m.m[2][3] * m.m[3][2];//6
	num.m[0][2] =
		m.m[0][1] * m.m[1][2] * m.m[3][3]//1
		+ m.m[0][2] * m.m[1][3] * m.m[3][1]//2
		+ m.m[0][3] * m.m[1][1] * m.m[3][2]//3
		- m.m[0][3] * m.m[1][2] * m.m[3][1]//4
		- m.m[0][2] * m.m[1][1] * m.m[3][3]//5
		- m.m[0][1] * m.m[1][3] * m.m[3][2];//6
	num.m[0][3] =
		-m.m[0][1] * m.m[1][2] * m.m[2][3]//1
		- m.m[0][2] * m.m[1][3] * m.m[2][1]//2
		- m.m[0][3] * m.m[1][1] * m.m[2][2]//3
		+ m.m[0][3] * m.m[1][2] * m.m[2][1]//4
		+ m.m[0][2] * m.m[1][1] * m.m[2][3]//5
		+ m.m[0][1] * m.m[1][3] * m.m[2][2];//6

	num.m[1][0] =
		-m.m[1][0] * m.m[2][2] * m.m[3][3]//1
		- m.m[1][2] * m.m[2][3] * m.m[3][0]//2
		- m.m[1][3] * m.m[2][0] * m.m[3][2]//3
		+ m.m[1][3] * m.m[2][2] * m.m[3][0]//4
		+ m.m[1][2] * m.m[2][0] * m.m[3][3]//5
		+ m.m[1][0] * m.m[2][3] * m.m[3][2];//6
	num.m[1][1] =
		m.m[0][0] * m.m[2][2] * m.m[3][3]//1
		+ m.m[0][2] * m.m[2][3] * m.m[3][0]//2
		+ m.m[0][3] * m.m[2][0] * m.m[3][2]//3
		- m.m[0][3] * m.m[2][2] * m.m[3][0]//4
		- m.m[0][2] * m.m[2][0] * m.m[3][3]//5
		- m.m[0][0] * m.m[2][3] * m.m[3][2];//6
	num.m[1][2] =
		-m.m[0][0] * m.m[1][2] * m.m[3][3]//1
		- m.m[0][2] * m.m[1][3] * m.m[3][0]//2
		- m.m[0][3] * m.m[1][0] * m.m[3][2]//3
		+ m.m[0][3] * m.m[1][2] * m.m[3][0]//4
		+ m.m[0][2] * m.m[1][0] * m.m[3][3]//5
		+ m.m[0][0] * m.m[1][3] * m.m[3][2];//6
	num.m[1][3] =
		m.m[0][0] * m.m[1][2] * m.m[2][3]//1
		+ m.m[0][2] * m.m[1][3] * m.m[2][0]//2
		+ m.m[0][3] * m.m[1][0] * m.m[2][2]//3
		- m.m[0][3] * m.m[1][2] * m.m[2][0]//4
		- m.m[0][2] * m.m[1][0] * m.m[2][3]//5
		- m.m[0][0] * m.m[1][3] * m.m[2][2];//6

	num.m[2][0] =
		m.m[1][0] * m.m[2][1] * m.m[3][3]//1
		+ m.m[1][1] * m.m[2][3] * m.m[3][0]//2
		+ m.m[1][3] * m.m[2][0] * m.m[3][1]//3
		- m.m[1][3] * m.m[2][1] * m.m[3][0]//4
		- m.m[1][1] * m.m[2][0] * m.m[3][3]//5
		- m.m[1][0] * m.m[2][3] * m.m[3][1];//6
	num.m[2][1] =
		-m.m[0][0] * m.m[2][1] * m.m[3][3]//1
		- m.m[0][1] * m.m[2][3] * m.m[3][0]//2
		- m.m[0][3] * m.m[2][0] * m.m[3][1]//3
		+ m.m[0][3] * m.m[2][1] * m.m[3][0]//4
		+ m.m[0][1] * m.m[2][0] * m.m[3][3]//5
		+ m.m[0][0] * m.m[2][3] * m.m[3][1];//6
	num.m[2][2] =
		m.m[0][0] * m.m[1][1] * m.m[3][3]//1
		+ m.m[0][1] * m.m[1][3] * m.m[3][0]//2
		+ m.m[0][3] * m.m[1][0] * m.m[3][1]//3
		- m.m[0][3] * m.m[1][1] * m.m[3][0]//4
		- m.m[0][1] * m.m[1][0] * m.m[3][3]//5
		- m.m[0][0] * m.m[1][3] * m.m[3][1];//6
	num.m[2][3] =
		-m.m[0][0] * m.m[1][1] * m.m[2][3]//1
		- m.m[0][1] * m.m[1][3] * m.m[2][0]//2
		- m.m[0][3] * m.m[1][0] * m.m[2][1]//3
		+ m.m[0][3] * m.m[1][1] * m.m[2][0]//4
		+ m.m[0][1] * m.m[1][0] * m.m[2][3]//5
		+ m.m[0][0] * m.m[1][3] * m.m[2][1];//6

	num.m[3][0] =
		-m.m[1][0] * m.m[2][1] * m.m[3][2]//1
		- m.m[1][1] * m.m[2][2] * m.m[3][0]//2
		- m.m[1][2] * m.m[2][0] * m.m[3][1]//3
		+ m.m[1][2] * m.m[2][1] * m.m[3][0]//4
		+ m.m[1][1] * m.m[2][0] * m.m[3][2]//5
		+ m.m[1][0] * m.m[2][2] * m.m[3][1];//6
	num.m[3][1] =
		m.m[0][0] * m.m[2][1] * m.m[3][2]//1
		+ m.m[0][1] * m.m[2][2] * m.m[3][0]//2
		+ m.m[0][2] * m.m[2][0] * m.m[3][1]//3
		- m.m[0][2] * m.m[2][1] * m.m[3][0]//4
		- m.m[0][1] * m.m[2][0] * m.m[3][2]//5
		- m.m[0][0] * m.m[2][2] * m.m[3][1];//6
	num.m[3][2] =
		-m.m[0][0] * m.m[1][1] * m.m[3][2]//1
		- m.m[0][1] * m.m[1][2] * m.m[3][0]//2
		- m.m[0][2] * m.m[1][0] * m.m[3][1]//3
		+ m.m[0][2] * m.m[1][1] * m.m[3][0]//4
		+ m.m[0][1] * m.m[1][0] * m.m[3][2]//5
		+ m.m[0][0] * m.m[1][2] * m.m[3][1];//6
	num.m[3][3] =
		m.m[0][0] * m.m[1][1] * m.m[2][2]//1
		+ m.m[0][1] * m.m[1][2] * m.m[2][0]//2
		+ m.m[0][2] * m.m[1][0] * m.m[2][1]//3
		- m.m[0][2] * m.m[1][1] * m.m[2][0]//4
		- m.m[0][1] * m.m[1][0] * m.m[2][2]//5
		- m.m[0][0] * m.m[1][2] * m.m[2][1];//6
	// 行列式で割る
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			result.m[i][j] = num.m[i][j] / det;
		}
	}
	return result;
}

// 平行移動行列(Matrix4x4)
Matrix4x4 MakeTranslateMatrix(const Vector3& translate) {
	Matrix4x4 matrix = {};
	matrix.m[0][0] = 1.0f;
	matrix.m[1][1] = 1.0f;
	matrix.m[2][2] = 1.0f;
	matrix.m[3][3] = 1.0f;
	matrix.m[3][0] = translate.x;
	matrix.m[3][1] = translate.y;
	matrix.m[3][2] = translate.z;
	return matrix;
}

// 拡大縮小行列(Matrix4x4)
Matrix4x4 MakeScaleMatrix(const Vector3& scale) {
	Matrix4x4 matrix = {};
	matrix.m[0][0] = scale.x;
	matrix.m[1][1] = scale.y;
	matrix.m[2][2] = scale.z;
	matrix.m[3][3] = 1.0f;
	return matrix;
}

// 回転行列(Matrix4x4)
// X軸回転行列
Matrix4x4  MakeRotateXMatrix(float radian) {
	Matrix4x4 matrix = {};
	matrix.m[0][0] = 1;
	matrix.m[1][1] = std::cosf(radian);
	matrix.m[1][2] = std::sinf(radian);
	matrix.m[2][1] = -std::sinf(radian);
	matrix.m[2][2] = std::cosf(radian);
	matrix.m[3][3] = 1;
	return matrix;
}

// Y軸回転行列
Matrix4x4  MakeRotateYMatrix(float radian) {
	Matrix4x4 matrix = {};
	matrix.m[0][0] = std::cosf(radian);
	matrix.m[0][2] = -std::sinf(radian);
	matrix.m[1][1] = 1;
	matrix.m[2][0] = std::sinf(radian);
	matrix.m[2][2] = std::cosf(radian);
	matrix.m[3][3] = 1;
	return matrix;
}

// Z軸回転行列
Matrix4x4  MakeRotateZMatrix(float radian) {
	Matrix4x4 matrix = {};
	matrix.m[0][0] = std::cosf(radian);
	matrix.m[0][1] = std::sinf(radian);
	matrix.m[1][0] = -std::sinf(radian);
	matrix.m[1][1] = std::cosf(radian);
	matrix.m[2][2] = 1;
	matrix.m[3][3] = 1;
	return matrix;
}

// 回転行列
Matrix4x4 MakeRotateMatrix(float roll, float pitch, float yaw) {
	Matrix4x4 rotateX = MakeRotateXMatrix(roll);
	Matrix4x4 rotateY = MakeRotateYMatrix(pitch);
	Matrix4x4 rotateZ = MakeRotateZMatrix(yaw);
	return Multiply(Multiply(rotateX, rotateY), rotateZ);
}

//　アフィン変換行列(Matrix4x4)
Matrix4x4 MakeAffineMatrix(const Vector3& scale, const Vector3& rotate, Vector3& translate) {
	// 拡大縮小行列、回転行列、平行移動行列を作成
	Matrix4x4 scaleMatrix = MakeScaleMatrix(scale);
	Matrix4x4 rotateMatrix = MakeRotateMatrix(rotate.x, rotate.y, rotate.z);
	Matrix4x4 translateMatrix = MakeTranslateMatrix(translate);
	// 拡大縮小、回転、平行移動の順で行列を乗算(W=SRT:[W:WorldMatrix][S=ScaleMatrix][R=RotateMatrix][T=TranslateMatrix])
	return Multiply(Multiply(scaleMatrix, rotateMatrix), translateMatrix);
}

// 透視投影行列
Matrix4x4 MakePerspectiveFovMatrix(float fovY, float aspectRatio, float nearClip, float farClip) {
	Matrix4x4 result = {};
	float f = 1.0f / std::tanf(fovY / 2.0f);
	result.m[0][0] = f / aspectRatio;
	result.m[1][1] = f;
	result.m[2][2] = farClip / (farClip - nearClip);
	result.m[2][3] = 1.0f;
	result.m[3][2] = (-nearClip * farClip) / (farClip - nearClip);
	return result;
}

// 正射影行列
Matrix4x4 MakeOrthographicMatrix(float left, float top, float right, float bottom, float nearClip, float farClip) {
	Matrix4x4 result = {};
	result.m[0][0] = 2.0f / (right - left);
	result.m[1][1] = 2.0f / (top - bottom);
	result.m[2][2] = 1.0f / (farClip - nearClip);
	result.m[3][0] = (left + right) / (left - right);
	result.m[3][1] = (top + bottom) / (bottom - top);
	result.m[3][2] = nearClip / (nearClip - farClip);
	result.m[3][3] = 1.0f;
	return result;
}

// ビューポート変換行列	
Matrix4x4 MakeViewportMatrix(float left, float top, float width, float height, float minDepth, float maxDepth) {
	Matrix4x4 result = {};
	result.m[0][0] = width / 2.0f;
	result.m[1][1] = -height / 2.0f;
	result.m[2][2] = maxDepth - minDepth;
	result.m[3][0] = left + width / 2.0f;
	result.m[3][1] = top + height / 2.0f;
	result.m[3][2] = minDepth;
	result.m[3][3] = 1.0f;
	return result;
}

// 行列の加算
Matrix4x4 Add(const Matrix4x4& m1, const Matrix4x4& m2) {
	Matrix4x4 result;
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			result.m[i][j] = m1.m[i][j] + m2.m[i][j];
		}
	}
	return result;
}

// 行列の減算
Matrix4x4 Subtract(const Matrix4x4& m1, const Matrix4x4& m2) {
	Matrix4x4 result;
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			result.m[i][j] = m1.m[i][j] - m2.m[i][j];
		}
	}
	return result;
}

// 行列の乗算
Matrix4x4 Multiply(const Matrix4x4& a, const Matrix4x4& b) {
	Matrix4x4 result = {};
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			result.m[i][j] = a.m[i][0] * b.m[0][j] + a.m[i][1] * b.m[1][j] +
				a.m[i][2] * b.m[2][j] + a.m[i][3] * b.m[3][j];
		}
	}
	return result;
}

// 行列の転置
Matrix4x4 Transpose(const Matrix4x4& m) {
	Matrix4x4 result = { 0 };
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			result.m[i][j] = m.m[j][i];
		}
	}
	return result;
}

// 単位行列の作成
Matrix4x4 MakeIdentity() {
	Matrix4x4 identity = { 0 };
	for (int i = 0; i < 4; ++i) {
		identity.m[i][i] = 1.0f;
	}
	return identity;
}

// 任意軸回転行列を作成（完成イメージに合わせた行ベクトル形式への修正）
Matrix4x4 MakeRotateAxisAngle(const Vector3& axis, float angle) {
	Matrix4x4 result{};
	float c = std::cosf(angle);
	float s = std::sinf(angle);
	float sub = 1.0f - c;

	// 行ベクトル形式(Row-Major)に合わせて、sinの項の符号と配置を修正
	result.m[0][0] = axis.x * axis.x * sub + c;
	result.m[0][1] = axis.x * axis.y * sub + axis.z * s;
	result.m[0][2] = axis.x * axis.z * sub - axis.y * s;
	result.m[0][3] = 0.0f;

	result.m[1][0] = axis.x * axis.y * sub - axis.z * s;
	result.m[1][1] = axis.y * axis.y * sub + c;
	result.m[1][2] = axis.y * axis.z * sub + axis.x * s;
	result.m[1][3] = 0.0f;

	result.m[2][0] = axis.x * axis.z * sub + axis.y * s;
	result.m[2][1] = axis.y * axis.z * sub - axis.x * s;
	result.m[2][2] = axis.z * axis.z * sub + c;
	result.m[2][3] = 0.0f;

	result.m[3][0] = 0.0f;
	result.m[3][1] = 0.0f;
	result.m[3][2] = 0.0f;
	result.m[3][3] = 1.0f;

	return result;
}

// ある方向からある方向への回転行列を作成
Matrix4x4 DirectionToDirection(const Vector3& from, const Vector3& to) {
	Vector3 nFrom = Normalize(from);
	Vector3 nTo = Normalize(to);
	float dot = Dot(nFrom, nTo);

	// 同じ向きの場合 (単位行列)
	if (dot >= 1.0f - 1.0e-5f) {
		return MakeIdentity();
	}

	// 真逆の向きの場合 (180度回転)
	if (dot <= -1.0f + 1.0e-5f) {
		// 完成イメージの rotateMatrix1 に合わせるため、まず Z軸 との外積を試す
		Vector3 axis = Cross(nFrom, { 0.0f, 0.0f, 1.0f });

		// Z軸と平行で外積が0になる場合は X軸 を使う
		if (Length(axis) < 1.0e-5f) {
			axis = Cross(nFrom, { 1.0f, 0.0f, 0.0f });
		}

		axis = Normalize(axis);
		// M_PI (3.141592...) を使用
		return MakeRotateAxisAngle(axis, 3.14159265f);
	}

	// 通常の回転
	Vector3 axis = Cross(nFrom, nTo);
	axis = Normalize(axis);
	float angle = acosf(dot);

	return MakeRotateAxisAngle(axis, angle);
}
#pragma endregion

#pragma region Quaternion
// 1. Quaternionの積 (ハミルトン積)
// 回転の合成に使用します。
Quaternion Multiply(const Quaternion& lhs, const Quaternion& rhs) {
	return Quaternion{
		lhs.w * rhs.x + lhs.x * rhs.w + lhs.y * rhs.z - lhs.z * rhs.y,
		lhs.w * rhs.y - lhs.x * rhs.z + lhs.y * rhs.w + lhs.z * rhs.x,
		lhs.w * rhs.z + lhs.x * rhs.y - lhs.y * rhs.x + lhs.z * rhs.w,
		lhs.w * rhs.w - lhs.x * rhs.x - lhs.y * rhs.y - lhs.z * rhs.z
	};
}

// 2. 単位Quaternionを返す
// 回転していない状態（初期状態）を表します。
Quaternion IdentityQuaternion() {
	return Quaternion{ 0.0f, 0.0f, 0.0f, 1.0f };
}

// 3. 共役Quaternionを返す
// ベクトル部分 (x, y, z) の符号を反転させたものです。
Quaternion Conjugate(const Quaternion& quaternion) {
	return Quaternion{ -quaternion.x, -quaternion.y, -quaternion.z, quaternion.w };
}

// 4. Quaternionのnorm (大きさ) を返す
// 各成分の二乗和の平方根です。
float Norm(const Quaternion& quaternion) {
	return std::sqrt(quaternion.x * quaternion.x +
		quaternion.y * quaternion.y +
		quaternion.z * quaternion.z +
		quaternion.w * quaternion.w);
}

// 5. 正規化したQuaternionを返す
// 長さを1にします。計算誤差の補正に必須です。
Quaternion Normalize(const Quaternion& quaternion) {
	float n = Norm(quaternion);
	if (n == 0.0f) return IdentityQuaternion(); // 0除算防止
	return Quaternion{ quaternion.x / n, quaternion.y / n, quaternion.z / n, quaternion.w / n };
}

// 6. 逆Quaternionを返す
// 逆回転を表します。公式は「共役 / (ノルムの二乗)」です。
Quaternion Inverse(const Quaternion& quaternion) {
	float n = Norm(quaternion);
	float n2 = n * n;
	if (n2 == 0.0f) return IdentityQuaternion(); // 0除算防止

	Quaternion conj = Conjugate(quaternion);
	return Quaternion{ conj.x / n2, conj.y / n2, conj.z / n2, conj.w / n2 };
}

Quaternion MakeRotateAxisAngleQuaternion(const Vector3& axis, float angle) {
	float sinHalf = std::sin(angle / 2.0f);
	float cosHalf = std::cos(angle / 2.0f);
	Vector3 nAxis = Normalize(axis); // 軸を正規化しておく

	return Quaternion{
		nAxis.x * sinHalf,
		nAxis.y * sinHalf,
		nAxis.z * sinHalf,
		cosHalf
	};
}

Vector3 RotateVector(const Vector3& vector, const Quaternion& quaternion) {
	// ベクトルをQuaternionに変換 (w=0)
	Quaternion vq = { vector.x, vector.y, vector.z, 0.0f };
	// q * v * conjugate(q)
	Quaternion result = Multiply(Multiply(quaternion, vq), Conjugate(quaternion));

	return Vector3{ result.x, result.y, result.z };
}

Matrix4x4 MakeRotateMatrix(const Quaternion& quaternion) {
	Matrix4x4 result = MakeIdentity();
	float x = quaternion.x;
	float y = quaternion.y;
	float z = quaternion.z;
	float w = quaternion.w;

	result.m[0][0] = 1.0f - 2.0f * (y * y + z * z);
	result.m[0][1] = 2.0f * (x * y + w * z);
	result.m[0][2] = 2.0f * (x * z - w * y);

	result.m[1][0] = 2.0f * (x * y - w * z);
	result.m[1][1] = 1.0f - 2.0f * (x * x + z * z);
	result.m[1][2] = 2.0f * (y * z + w * x);

	result.m[2][0] = 2.0f * (x * z + w * y);
	result.m[2][1] = 2.0f * (y * z - w * x);
	result.m[2][2] = 1.0f - 2.0f * (x * x + y * y);

	return result;
}

Quaternion Slerp(const Quaternion& q0, const Quaternion& q1, float t) {
	// 1. 内積を求める
	float dot = q0.x * q1.x + q0.y * q1.y + q0.z * q1.z + q0.w * q1.w;

	Quaternion target_q1 = q1;

	// 2. 内積が負の場合、もう片方の回転を利用して最短経路を通るようにする
	if (dot < 0.0f) {
		target_q1 = { -q1.x, -q1.y, -q1.z, -q1.w }; // q1を反転
		dot = -dot; // 内積も反転
	}

	// 3. なす角を求める
	// dotが1.0fに近い（平行に近い）場合、acosでエラーや誤差が出るのを防ぐ
	if (dot >= 1.0f - 1.0e-5f) {
		// 線形補間で代用（誤差が無視できる範囲）
		return {
			(1.0f - t) * q0.x + t * target_q1.x,
			(1.0f - t) * q0.y + t * target_q1.y,
			(1.0f - t) * q0.z + t * target_q1.z,
			(1.0f - t) * q0.w + t * target_q1.w
		};
	}

	float theta = std::acos(dot);

	// 4. 補間係数 scale0, scale1 を求める
	float sinTheta = std::sin(theta);
	float scale0 = std::sin((1.0f - t) * theta) / sinTheta;
	float scale1 = std::sin(t * theta) / sinTheta;

	// 5. それぞれの補間係数を利用して補間後の Quaternion を求める
	return {
		scale0 * q0.x + scale1 * target_q1.x,
		scale0 * q0.y + scale1 * target_q1.y,
		scale0 * q0.z + scale1 * target_q1.z,
		scale0 * q0.w + scale1 * target_q1.w
	};
}
#pragma endregion

#pragma region 演算子オーバーロード
// 二公演算子
Vector3 operator+(const Vector3& v1, const Vector3& v2) {
	return Add(v1, v2);
}
Vector3 operator-(const Vector3& v1, const Vector3& v2) {
	return Subtract(v1, v2);
}
Vector3 operator*(float s, const Vector3& v) {
	return Multiply(s, v);
}
Vector3 operator*(const Vector3& v, float s) {
	return s * v;
}
Vector3 operator/(const Vector3& v, float s) {
	return Multiply(1.0f / s, v);
}
Matrix4x4 operator+(const Matrix4x4& m1, const Matrix4x4& m2) {
	return Add(m1, m2);
}
Matrix4x4 operator-(const Matrix4x4& m1, const Matrix4x4& m2) {
	return Subtract(m1, m2);
}
Matrix4x4 operator*(const Matrix4x4& m1, const Matrix4x4& m2) {
	return Multiply(m1, m2);
}
// 単項演算子
Vector3 operator-(const Vector3& v) {
	return { -v.x,-v.y,-v.z };
}
Vector3 operator+(const Vector3& v) {
	return v;
}
// 複合代入演算子
Vector3& operator*=(Vector3& v, float s) {
	v.x *= s;
	v.y *= s;
	v.z *= s;
	return v;
}
Vector3& operator-=(Vector3& v1, const Vector3& v2) {
	v1.x -= v2.x;
	v1.y -= v2.y;
	v1.z -= v2.z;
	return v1;
}
Vector3& operator+=(Vector3& v1, const Vector3& v2) {
	v1.x += v2.x;
	v1.y += v2.y;
	v1.z += v2.z;
	return v1;
}
Vector3& operator/=(Vector3& v, float s) {
	v.x /= s;
	v.y /= s;
	v.z /= s;
	return v;
}
#pragma endregion