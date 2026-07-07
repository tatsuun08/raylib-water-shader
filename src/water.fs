// --- water.fs の変更：広範囲なギラギラと細かい波への対応 ---
#version 330

in vec3 fragPos;
out vec4 finalColor;

uniform vec3 viewPos;
uniform float time;

void main() {
    // 頂点シェーダー（VS）の新しい細かい波の式に完全に同期させた傾き（微分）の計算
    // 1. ゆったりした波の傾き
    float dx = cos(fragPos.x * 1.5 + time * 1.2) * 0.225; // 0.15 * 1.5
    float dz = -sin(fragPos.z * 1.8 + time * 0.9) * 0.216; // 0.12 * 1.8

    // 2. 中くらいの波（斜め方向）の傾き
    float diag = cos((fragPos.x + fragPos.z) * 3.0 + time * 2.5) * 0.24; // 0.08 * 3.0
    dx += diag;
    dz += diag;

    // 3. 小さく細かいさざ波の傾き
    dx -= sin(fragPos.x * 6.5 - time * 3.8) * 0.195; // 0.03 * 6.5
    dz += cos(fragPos.z * 7.1 + time * 4.5) * 0.1775; // 0.025 * 7.1

    // 4. さらに細かい「粒」のさざ波の傾き（これらがチカチカを生む）
    float diag2 = cos((fragPos.x - fragPos.z) * 10.0 + time * 5.0) * 0.15; // 0.015 * 10.0
    dx += diag2;
    dz -= diag2; // (pos.x - pos.z)なので
    
    // 微分を足し合わせた法線
    vec3 normal = normalize(vec3(-dx, 1.0, -dz));

    // ベクトルの準備
vec3 lightDir = normalize(vec3(5.0, 10.0, 3.0)); // 太陽光の方向
vec3 viewDir = normalize(viewPos - fragPos);     // カメラへの方向

// Phongライティングモデル
// ① 環境光
vec3 ambientColor = vec3(0.05, 0.18, 0.28);

// ② 拡散反射
float diff = max(dot(normal, lightDir), 0.0);
vec3 waterBaseColor = vec3(0.08, 0.4, 0.6);
vec3 diffuseColor = waterBaseColor * diff;

// ③ 鏡面反射（太陽の大胆なぎらつき）
vec3 halfDir = normalize(lightDir + viewDir);

// 指数を「25.0」付近まで下げることで、どの角度から見ても太陽光が常に全体的にぎらつきます
float spec = pow(max(dot(normal, halfDir), 0.0), 25.0); 
vec3 specularColor = vec3(1.0, 1.0, 0.9) * spec * 2.5; // 眩しさを2.5倍に強化

// ④ フレネル効果
float fresnel = pow(1.0 - max(dot(normal, viewDir), 0.0), 3.0);
vec3 skyColor = vec3(0.75, 0.88, 1.0);

// すべての光を統合
vec3 finalRGB = ambientColor + diffuseColor + specularColor;
finalRGB = mix(finalRGB, skyColor, fresnel * 0.5);

finalColor = vec4(finalRGB, 0.95);
}