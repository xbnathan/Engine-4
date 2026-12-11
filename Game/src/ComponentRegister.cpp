#include "Engine4/SceneSerialiser.h"
#include <nlohmann/json.hpp>

namespace engine4game {

    void RegisterGameComponents()
    {
        engine4::SceneSerialiser::RegisterComponent("PlayerController",
            [](engine4::GameObject& object, const nlohmann::json& data)
            {
                auto* controller = object.AddComponent<engine4game::PlayerController>();
                controller->SetMoveSpeed(data.value("movementSpeed", 200.0f));
            },
            [](const engine4::GameObject& object)
            {
                auto* controller = object.GetComponent<engine4game::PlayerController>();

                return nlohmann::json{
                    {"movementSpeed", controller->GetMoveSpeed()}
                };
            }
        );

        engine4::SceneSerialiser::RegisterComponent("HealthComponent",
            [](engine4::GameObject& object, const nlohmann::json& data)
            {
                auto* health = object.AddComponent<engine4game::HealthComponent>();
                health->SetHealth(data.value("health", 100.0f));
            },
            [](const engine4::GameObject& object)
            {
                auto* health = object.GetComponent<engine4game::HealthComponent>();

                return nlohmann::json{
                    {"health", health->GetHealth()}
                };
            }
        );

        engine4::SceneSerialiser::RegisterComponent("DamageComponent",

            [](engine4::GameObject& object, const nlohmann::json& entry)
            {
                auto* damage = object.AddComponent<DamageComponent>();
                damage->SetDamage(entry.value("damage", 10.0f));
            },

            [](const engine4::GameObject& object)
            {
                auto* damage = object.GetComponent<DamageComponent>();

                return nlohmann::json{
                    {"damage", damage->GetDamage()}
                };
            }
        );

        engine4::SceneSerialiser::RegisterComponent("CheckpointComponent",
            [](engine4::GameObject& object, const nlohmann::json& data)
            {
                auto* checkpoint = object.AddComponent<CheckpointComponent>();
                checkpoint->SetCheckpointNumber(data.value("checkpointNumber", 1));
            },
            [](const engine4::GameObject& object)
            {
                auto* checkpoint = object.GetComponent<CheckpointComponent>();
                return nlohmann::json{
                    {"checkpointNumber", checkpoint->GetCheckpointNumber()}
                };
            }
        );
    }

}