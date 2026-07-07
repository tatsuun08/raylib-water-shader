#include <raylib.h>
#include <cmath>

using namespace std;

int main() {
    // 1. ウィンドウの初期化
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Raylib - Water Shader Window");

    // 2. 3Dカメラの設定（マウスのドラッグでぐるぐる動かせます）
    Camera3D camera = { 0 };
    camera.position = (Vector3){ 0.0f, 10.0f, 15.0f }; // カメラの位置
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };      // カメラの見つめる先(原点に向けて)
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // 上方向の軸(y軸が上方向　Onehot)
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    // 3. 水面となる「板」のメッシュ（ポリゴン）を作成
    // 横20×縦20のサイズで、細かく波打たせるために50×50に分割しておく
    Mesh mesh = GenMeshPlane(20.0f, 20.0f, 50, 50);
    Model model = LoadModelFromMesh(mesh);

    // 4. カスタムシェーダーの読み込み
    Shader shader = LoadShader("src/water.vs", "src/water.fs");
    
    // 作成した板の「マテリアル（質感）」にシェーダーをセット
    model.materials[0].shader = shader;

    // シェーダーに「時間」を渡すための場所（位置）を取得
    int timeLoc = GetShaderLocation(shader, "time");
    // シェーダーにカメラのポジションをバッファの確保
    int viewPosLoc = GetShaderLocation(shader, "viewPos");

    float seconds = 0.0f;
    SetTargetFPS(60); // 60FPSに固定

    // メインループ
    while (!WindowShouldClose()) {
        // カメラの更新（自由に視点を動かせるモード）
        // UpdateCamera(&camera, CAMERA_FREE);
        // 2. 【追加】右クリックが押されている間だけ、自前でカメラを回転させる
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            // マウスが前のフレームからどれだけ動いたか（移動量）を取得
            Vector2 mouseDelta = GetMouseDelta();
            
            float rotationSpeed = 0.005f; // 回転の速さ（好みに合わせて調整してください）

            // 現在のカメラのX座標とZ座標を保存
            float x = camera.position.x;
            float z = camera.position.z;

            // 【左右の回転】数学の回転行列を使って、中心(0,0,0)の周りを回す
            camera.position.x = x * cos(mouseDelta.x * rotationSpeed) - z * sin(mouseDelta.x * rotationSpeed);
            camera.position.z = x * sin(mouseDelta.x * rotationSpeed) + z * cos(mouseDelta.x * rotationSpeed);

            // 【上下の移動】マウスの上下の動きに合わせて、カメラの高さを変える
            camera.position.y += mouseDelta.y * 0.05f;

            // カメラが地面に潜ったり、真上に行きすぎたりしないように限界値を設定
            if (camera.position.y < 1.0f)  camera.position.y = 1.0f;
            if (camera.position.y > 20.0f) camera.position.y = 20.0f;
        }
        // 3. 【追加】マウスホイールでズームイン・ズームアウト
        float wheel = GetMouseWheelMove();
        if (wheel != 0.0f) {
            // カメラをターゲット(0,0,0)に向かって近づけたり遠ざけたりする
            camera.position.x -= camera.position.x * wheel * 0.1f;
            camera.position.y -= camera.position.y * wheel * 0.1f;
            camera.position.z -= camera.position.z * wheel * 0.1f;
        }
        // 時間の更新とシェーダーへの転送
        seconds += GetFrameTime();
        SetShaderValue(shader, timeLoc, &seconds, SHADER_UNIFORM_FLOAT);
        // カメラの3D座標をシェーダーへ送る
        SetShaderValue(shader, viewPosLoc, &camera.position, SHADER_UNIFORM_VEC3);

        // 描画処理
        BeginDrawing();
            ClearBackground(DARKGRAY); // 背景をダークグレーに

            BeginMode3D(camera);
                // シェーダーが適用された水面のモデルを描画
                DrawModel(model, (Vector3){ 0, 0, 0 }, 1.0f, WHITE);
                DrawGrid(20, 1.0f); // 位置関係がわかりやすいように格子を表示
            EndMode3D();

            DrawFPS(10, 10);
        EndDrawing();
    }

    // 後片付け
    UnloadShader(shader);
    UnloadModel(model);
    CloseWindow();

    return 0;
}