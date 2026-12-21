#include "Engine4/SceneManagement/SceneSerialiser.h"

namespace engine4game 
{
    void RegisterGameComponents()
    {
        // register player controller
        engine4::SceneSerialiser::RegisterComponent("PlayerController",
            [](engine4::GameObject& object, const nlohmann::json& data)
            {
                auto* controller = object.AddComponent<engine4game::PlayerController>();
                controller->SetMoveSpeed(data.value("movementSpeed", 200.0f));
            },
            [](const engine4::GameObject& object)
            {
                auto* controller = object.GetComponent<engine4game::PlayerController>();

                return nlohmann::json
                {
                    {"movementSpeed", controller->GetMoveSpeed()}
                };
            }
        );

        // register health component
        engine4::SceneSerialiser::RegisterComponent("HealthComponent",
            [](engine4::GameObject& object, const nlohmann::json& data)
            {
                auto* health = object.AddComponent<engine4game::HealthComponent>();
                health->SetHealth(data.value("health", 100.0f));
            },
            [](const engine4::GameObject& object)
            {
                auto* health = object.GetComponent<engine4game::HealthComponent>();

                return nlohmann::json
                {
                    {"health", health->GetHealth()}
                };
            }
        );

        // register damage component
        engine4::SceneSerialiser::RegisterComponent("DamageComponent",

            [](engine4::GameObject& object, const nlohmann::json& entry)
            {
                auto* damage = object.AddComponent<DamageComponent>();
                damage->SetDamage(entry.value("damage", 10.0f));
            },

            [](const engine4::GameObject& object)
            {
                auto* damage = object.GetComponent<DamageComponent>();

                return nlohmann::json
                {
                    {"damage", damage->GetDamage()}
                };
            }
        );

        // register checkpoint component
        engine4::SceneSerialiser::RegisterComponent("CheckpointComponent",
            [](engine4::GameObject& object, const nlohmann::json& data)
            {
                auto* checkpoint = object.AddComponent<CheckpointComponent>();
                checkpoint->SetCheckpointNumber(data.value("checkpointNumber", 1));
            },
            [](const engine4::GameObject& object)
            {
                auto* checkpoint = object.GetComponent<CheckpointComponent>();
                return nlohmann::json
                {
                    {"checkpointNumber", checkpoint->GetCheckpointNumber()}
                };
            }
        );

        // register enemy component
        engine4::SceneSerialiser::RegisterComponent("EnemyComponent",
            [](engine4::GameObject& object, const nlohmann::json& data)
            {
                auto* enemy = object.AddComponent<EnemyComponent>();
                enemy->SetEnemyID(data.value("enemyID", 1));
            },
            [](const engine4::GameObject& object)
            {
                auto* enemy = object.GetComponent<EnemyComponent>();
                return nlohmann::json
                {
                    {"enemyID", enemy->GetEnemyID()}
                };
            }
        );

        // register projectile component
        engine4::SceneSerialiser::RegisterComponent("ProjectileComponent",
            [](engine4::GameObject& object, const nlohmann::json& data)
            {
                auto* projectile = object.AddComponent<engine4game::ProjectileComponent>();
                engine4::Vector2 position{ data.value("startX", 0.0f), data.value("startY", 0.0f) };
                projectile->Initialise(position, nullptr, data.value("maxDistance", 100.0f));
            },
            [](const engine4::GameObject& object)
            {
                auto* projectile = object.GetComponent<engine4game::ProjectileComponent>();
                auto position = projectile->GetStartPosition();

                return nlohmann::json
                {
                    {"startX", position.x},
                    {"startY", position.y},
                    {"maxDistance", projectile->GetMaxDistance()}
                };
            }
        );
    }
}