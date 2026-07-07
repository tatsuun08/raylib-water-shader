#version 330

in vec3 vertexPosition;
in vec3 vertexNormal;
uniform mat4 mvp;
uniform float time;

out vec3 fragPos;
out vec3 fragNormal; // ★FSへ正確な法線をバトンタッチする

void main() {
    vec3 gridPos = vertexPosition;
    vec3 displacedPos = gridPos;
    
    // ==========================================
    // 波の設定（ここを調整して理想の波を作れます）
    // ==========================================
    // 波1（メインの大きな波）
    vec2 dir1 = normalize(vec2(1.0, 0.2)); // 進む方向
    float amp1 = 0.18;                     // 高さ（振幅）
    float freq1 = 1.5;                     // 細かさ（周波数）
    float speed1 = 2.0;                    // 速さ
    float steep1 = 0.7;                    // ★尖り具合 (0.0で普通のサイン波、1.0で超激尖り)

    // 波2（交差する細なさざ波）
    vec2 dir2 = normalize(vec2(-0.4, 1.0));
    float amp2 = 0.08;
    float freq2 = 3.5;
    float speed2 = 3.5;
    float steep2 = 0.6;

    // ==========================================
    // 1. ゲルストナー波の位置計算（X, Y, Zすべてを動かす）
    // ==========================================
    // 波1の計算
    float phase1 = dot(dir1, gridPos.xz) * freq1 + time * speed1;
    displacedPos.x += steep1 * amp1 * dir1.x * cos(phase1);
    displacedPos.z += steep1 * amp1 * dir1.y * cos(phase1);
    displacedPos.y += amp1 * sin(phase1);

    // 波2の計算（重ね合わせ）
    float phase2 = dot(dir2, gridPos.xz) * freq2 + time * speed2;
    displacedPos.x += steep2 * amp2 * dir2.x * cos(phase2);
    displacedPos.z += steep2 * amp2 * dir2.y * cos(phase2);
    displacedPos.y += amp2 * sin(phase2);

    // ==========================================
    // 2. 数学的な微分の力で、正確な法線（面の向き）を割り出す
    // ==========================================
    float wa1 = freq1 * amp1;
    float wa2 = freq2 * amp2;
    
    float s1 = sin(phase1);
    float c1 = cos(phase1);
    float s2 = sin(phase2);
    float c2 = cos(phase2);

    // 接線（Tangent）と従法線（Binormal）を数式から導出
    vec3 tangent = vec3(
        1.0 - (steep1 * wa1 * dir1.x * dir1.x * s1) - (steep2 * wa2 * dir2.x * dir2.x * s2),
        (wa1 * dir1.x * c1) + (wa2 * dir2.x * c2),
        -(steep1 * wa1 * dir1.x * dir1.y * s1) - (steep2 * wa2 * dir2.x * dir2.y * s2)
    );

    vec3 binormal = vec3(
        -(steep1 * wa1 * dir1.x * dir1.y * s1) - (steep2 * wa2 * dir2.x * dir2.y * s2),
        (wa1 * dir1.y * c1) + (wa2 * dir2.y * c2),
        1.0 - (steep1 * wa1 * dir1.y * dir1.y * s1) - (steep2 * wa2 * dir2.y * dir2.y * s2)
    );

    // 2つのベクトルの外積から、垂直な法線を取り出す
    fragNormal = normalize(cross(binormal, tangent));
    
    // ラスタライザへ向けて出力
    fragPos = displacedPos;
    gl_Position = mvp * vec4(displacedPos, 1.0);
}