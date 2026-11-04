#pragma once

#include "Neo/GameObject.h"
#include "Neo/Transform.h"
#include <Neo/Engine.h>
#include <Neo/Texture.h>
#include <Neo/Input.h>

#include <memory> 
#include <cstdint>

#include "../Components/PlayerController.h"
#include "../Systems/CollisionSystem.h"

namespace neogame {

   //Extends from the Engine's Application class.
   class DemoGame final : public neo::Application {
   public:
       DemoGame(std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept;

       bool Start(neo::Engine& engine) override;
       void FixedUpdate(neo::Engine& engine, float seconds) override;
       void Render(neo::Engine& engine) override;
       void Stop(neo::Engine& engine) override;

   private:
       std::shared_ptr <const neo::Texture> texture;
       std::shared_ptr <const neo::Texture> floortexture;

       neo::GameObject player_;
       neo::GameObject floor_;
	   neo::Input input_;

       neogame::PlayerController* playerController_ = nullptr;
	   neogame::CollisionSystem collisionSystem_;

       float previousTime_ = 0.0f;
       float currentTime_ = 0.0f;
   };

}
