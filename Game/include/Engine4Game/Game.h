#pragma once

#include <Engine4/Engine.h>
#include "Engine4/PhysicsSystem.h"
#include "Engine4/Scene.h"
#include <Engine4/Camera.h>
#include <Engine4/SpriteComponent.h>

#include "Components/PlayerController.h"
#include "Components/HealthComponent.h"
#include "Components/DamageComponent.h"
#include "Components/CheckpointComponent.h"
#include "Components/EnemyComponent.h"
#include "Components/ProjectileComponent.h"


namespace engine4game {

   //Extends from the Engine's Application class.
   class DemoGame final : public engine4::Application {
   public:
       DemoGame(std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept;

       bool Start(engine4::Engine& engine) override;
       void FixedUpdate(engine4::Engine& engine, float seconds) override;
       void HandleInput(engine4::Engine& engine);
       void Render(engine4::Engine& engine) override;
	   void RenderImGui(engine4::Engine& engine);
       void Stop(engine4::Engine& engine) override;

   private:

	   //engine4game::CollisionSystem collisionSystem_;
	   engine4::PhysicsSystem physicsSystem_;
	   engine4::Scene scene_;
       engine4::Camera camera;

       float previousTime_ = 0.0f;
       float currentTime_ = 0.0f;

       std::string currentLevel = "scenes/Level1.json";
       int activeCheckpointNumber = 0;
       int nextEnemyID = 1;
   };

}
