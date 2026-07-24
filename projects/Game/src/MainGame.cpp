// CreateDefaultScene.cpp
// デフォルトのシーンを生成します

#include <numbers>

#include <UniDx.h>
#include <UniDx/Scene.h>
#include <UniDx/PrimitiveRenderer.h>
#include <UniDx/GltfModel.h>
#include <UniDx/Canvas.h>
#include <UniDx/TextMesh.h>
#include <UniDx/Font.h>
#include <UniDx/Image.h>
#include <UniDx/LightManager.h>

#include "CameraController.h"
#include "Player.h"
#include "LightController.h"

#include <thread>
#include "MainGame.h"


using namespace std;
using namespace UniDx;


void MainGame::createMap()
{
    // マテリアルの作成
    auto wallMat = std::make_shared<Material>();
    auto floorMat = std::make_shared<Material>();
    auto coinMat = std::make_shared<Material>();

    // シェーダを指定してコンパイル
    wallMat->shader->compile<VertexPNT>(u8"resource/AlbedoShadeSpec.hlsl");
    floorMat->shader->compile<VertexPNT>(u8"resource/AlbedoShadeSpec.hlsl");
    floorMat->color = Color(0.85f, 0.8f, 0.85f);
    coinMat->shader->compile<VertexPN>(u8"resource/ShadeSpec.hlsl");
    coinMat->color = Color(1.0f, 0.9f, 0.1f);

    // 床テクスチャ作成
    auto floorTex = std::make_shared<Texture>();
    floorTex->Load(u8"resource/floor.png");
    floorMat->AddTexture(std::move(floorTex));

    // 壁テクスチャ作成
    auto wallTex = std::make_shared<Texture>();
    wallTex->Load(u8"resource/wall.png");
    wallMat->AddTexture(std::move(wallTex));

    // マップ作成
    auto map = make_unique<GameObject>();

    // 床----------------------------------------------------------------------------------------------

    auto rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    auto floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb), make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(0, -0.5f, 0); //外周
    Transform::SetParent(move(floor), map->transform);  // 親をマップにする

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(5, -0.5f, 0); //外周
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor", CubeRenderer::create<VertexPNT>(floorMat),
        move(rb), make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(-5, -0.5f, 0); //外周
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",
        CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),
        make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(-5, -0.5f, 5);    

    // 親をマップにする
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",
        CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),
        make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(-10, -0.5f, 5);   //外周

    // 親をマップにする
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(0, -1.0f, 5);
    // 親をマップにする
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(-15, -0.5f, 10);  //外周
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(15, -0.5f, 10);   //外周
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(-15, -0.5f, 15);  //外周
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(15, -0.5f, 15);   //外周
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(-15, -0.5f, 20);  //外周
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(15, -0.5f, 20);   //外周
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(-10, -1, 20);
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(10, 0, 20);
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(-10, -0.5f, 25);  //外周
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(10, -0.5f, 25);   //外周
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(-5, -1, 25);
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(5, -0.5f, 25);
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(-5, -0.5f, 30);   //外周
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(5, -0.5f, 30);    //外周
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(0, -0.5f, 30);
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(0, -1, 25);
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(0, -0.5f, 20);
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(-5, -0.5f, 20);
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(5, -0.5f, 20);
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(-5, -0.5f, 15);
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(5, -0.5f, 15);
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(-10, -0.5f, 15);
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(10, -0.5f, 15);
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",
        CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),
        make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(5, -1.5f, 5);

    // 親をマップにする
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",
        CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),
        make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(10, -0.5f, 5);

    // 親をマップにする
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",
        CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),
        make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(10, -0.5f, 10);

    // 親をマップにする
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",
        CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),
        make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(-10, -0.5f, 10);

    // 親をマップにする
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",
        CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),
        make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(-5, -1, 10);

    // 親をマップにする
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",
        CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),
        make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(0, 0, 10);

    // 親をマップにする
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",
        CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),
        make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(0, -0.5f, 15);

    // 親をマップにする
    Transform::SetParent(move(floor), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    floor = make_unique<GameObject>(u8"Floor",
        CubeRenderer::create<VertexPNT>(floorMat),
        move(rb),
        make_unique<AABBCollider>());
    floor->transform->localScale = Vector3(5, 1, 5);
    floor->transform->localPosition = Vector3(5, -1, 10);

    // 親をマップにする
    Transform::SetParent(move(floor), map->transform);

    // 壁----------------------------------------------------------------------------------------------------------
    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    auto wall = make_unique<GameObject>(u8"壁",
        CubeRenderer::create<VertexPNT>(wallMat),
        move(rb),
        make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(5, 3, 1);
    wall->transform->localPosition = Vector3(0, 1.5f, -3);

    // 親をマップにする
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁",CubeRenderer::create<VertexPNT>(wallMat),
        move(rb),make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(5, 3, 1);
    wall->transform->localPosition = Vector3(5, 1.5f, -3);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁",CubeRenderer::create<VertexPNT>(wallMat),
        move(rb),make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(1, 3, 5);
    wall->transform->localPosition = Vector3(-18, 1.5f, 10);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁",CubeRenderer::create<VertexPNT>(wallMat),
        move(rb),make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(5, 3, 1);
    wall->transform->localPosition = Vector3(-5, 1.5f, -3);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁",CubeRenderer::create<VertexPNT>(wallMat),
        move(rb),make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(1, 3, 5);
    wall->transform->localPosition = Vector3(-8, 1.5f, 0);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb),make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(1, 3, 5);
    wall->transform->localPosition = Vector3(8, 1.5f, 0);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁",CubeRenderer::create<VertexPNT>(wallMat),
        move(rb),make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(4, 3, 1);
    wall->transform->localPosition = Vector3(-10.5f, 1.5f, 2);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁",CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(4, 3, 1);
    wall->transform->localPosition = Vector3(10.5f, 1.5f, 2);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁",CubeRenderer::create<VertexPNT>(wallMat),
        move(rb),make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(1, 3, 4);
    wall->transform->localPosition = Vector3(-13, 1.5f, 4.5f);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁",CubeRenderer::create<VertexPNT>(wallMat),
        move(rb),make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(1, 3, 4);
    wall->transform->localPosition = Vector3(13, 1.5f, 4.5f);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁",CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(5, 3, 1);
    wall->transform->localPosition = Vector3(-15, 1.5f, 7);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁",CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(5, 3, 1);
    wall->transform->localPosition = Vector3(15, 1.5f, 7);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(1, 3, 5);
    wall->transform->localPosition = Vector3(18, 1.5f, 10);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(1, 3, 5);
    wall->transform->localPosition = Vector3(-18, 1.5f, 15);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(1, 3, 5);
    wall->transform->localPosition = Vector3(18, 1.5f, 15);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(1, 3, 5);
    wall->transform->localPosition = Vector3(-18, 1.5f, 20);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(1, 3, 5);
    wall->transform->localPosition = Vector3(18, 1.5f, 20);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(5, 3, 1);
    wall->transform->localPosition = Vector3(-15, 1.5f, 23);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(5, 3, 1);
    wall->transform->localPosition = Vector3(15, 1.5f, 23);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(1, 3, 4);
    wall->transform->localPosition = Vector3(-13, 1.5f, 25.5f);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(1, 3, 4);
    wall->transform->localPosition = Vector3(13, 1.5f, 25.5f);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(5, 3, 1);
    wall->transform->localPosition = Vector3(-10, 1.5f, 28);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(5, 3, 1);
    wall->transform->localPosition = Vector3(10, 1.5f, 28);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(1, 3, 4);
    wall->transform->localPosition = Vector3(-8, 1.5f, 30.5f);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(1, 3, 4);
    wall->transform->localPosition = Vector3(8, 1.5f, 30.5f);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(5, 3, 1);
    wall->transform->localPosition = Vector3(-5, 1.5f, 33);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(5, 3, 1);
    wall->transform->localPosition = Vector3(5, 1.5f, 33);
    Transform::SetParent(move(wall), map->transform);

    rb = make_unique<Rigidbody>();
    rb->gravityScale = 0;
    rb->mass = numeric_limits<float>::infinity();
    wall = make_unique<GameObject>(u8"壁", CubeRenderer::create<VertexPNT>(wallMat),
        move(rb), make_unique<AABBCollider>());
    wall->transform->localScale = Vector3(5, 3, 1);
    wall->transform->localPosition = Vector3(0, 1.5f, 33);
    Transform::SetParent(move(wall), map->transform);

    //コイン----------------------------------------------------------------------------------------------------------------------
    auto coin = make_unique<GameObject>(u8"Coin",
        make_unique<GltfModel>(),
        make_unique<Rigidbody>(),
        make_unique<SphereCollider>(Vector3(0, -0.1f, 0), 0.4f));
    auto model = coin->GetComponent<GltfModel>(true);
    model->Load<VertexPN>(u8"resource/coin.glb", coinMat);
    coin->transform->localPosition = Vector3(5.0f, 1, 0);
    coin->transform->localScale = Vector3(2, 2, 2);
    Transform::SetParent(move(coin), map->transform);

    coin = make_unique<GameObject>(u8"Coin",
        make_unique<GltfModel>(),
        make_unique<Rigidbody>(),
        make_unique<SphereCollider>(Vector3(0, -0.1f, 0), 0.4f));
    model = coin->GetComponent<GltfModel>(true);
    model->Load<VertexPN>(u8"resource/coin.glb", coinMat);
    coin->transform->localScale = Vector3(2, 2, 2);
    coin->transform->localPosition = Vector3(0, 1, 10);
    Transform::SetParent(move(coin), map->transform);


    mapObj = move(map);
}


unique_ptr<UniDx::Scene> MainGame::CreateScene()
{
    // -- プレイヤー --
    auto playerObj = make_unique<GameObject>(u8"プレイヤー",
        make_unique<GltfModel>(),
        make_unique<Rigidbody>(),
        make_unique<SphereCollider>(Vector3(0, -0.65f, 0)),
        make_unique<Player>()
        );
    auto model = playerObj->GetComponent<GltfModel>(true);
    model->Load<VertexSkin>(
        u8"resource/Chocobo001_11k.glb",
        u8"resource/SkinBasic.hlsl");
    playerObj->transform->localPosition = Vector3(0, 1.0f, 0);
    playerObj->transform->localRotation = Quaternion::Euler(0, 0, 0);

    // -- カメラ --
    auto cameraBehaviour = make_unique<CameraController>();
    cameraBehaviour->player = playerObj->GetComponent<Player>(true);

    // -- ライト --
    LightManager::getInstance()->ambientColor = Color(0.4f, 0.4f, 0.4f, 1.0f);
    auto light = make_unique<GameObject>(u8"ディレクショナルライト", make_unique<Light>());
    light->transform->localPosition = Vector3(4, 3, -3);
    light->transform->localRotation = Quaternion::Euler(30, 60, 0.0f);

    // -- UI --
    auto font = make_shared<Font>();
    font->Load(u8"resource/M PLUS 1.spritefont");
    auto textMesh = make_unique<TextMesh>();
    textMesh->font = font;
    textMesh->text = u8"WASD:いどう\nIJKL:カメラ";

    auto textObj = make_unique<GameObject>(u8"テキスト", textMesh);
    textObj->transform->localPosition = Vector3(100, 20, 0);
    textObj->transform->localScale = Vector3(0.6f, 0.6f, 1.0f);

    auto scoreMesh = make_unique<TextMesh>();
    scoreMesh->font = font;
    scoreMesh->text = u8"0";
    scoreTextMesh = scoreMesh.get();

    auto scoreTextObj = make_unique<GameObject>(u8"スコア", scoreMesh);
    scoreTextObj->transform->localPosition = Vector3(480, 20, 0);

    auto canvas = make_unique<Canvas>();
    canvas->LoadDefaultMaterial(u8"resource");

    // -- マップデータ --
    createMap();

    // シーンを作って戻す
    return make_unique<Scene>(

        make_unique<GameObject>(u8"オブジェクトルート",
            move(playerObj),
            move(mapObj)
        ),

        move(light),

        make_unique<GameObject>(u8"カメラルート", Vector3(0, 3, -5),
            make_unique<Camera>(),
            move(cameraBehaviour)
        ),

        make_unique<GameObject>(u8"UI",
            move(canvas),
            move(textObj),
            move(scoreTextObj)
        )
    );
}


MainGame::~MainGame()
{
}


void MainGame::AddScore(int n)
{
    score += n;
    scoreTextMesh->text = ToString(score);
}
