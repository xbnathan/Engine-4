#pragma once

namespace engine4game 
{
    class EnemyComponent : public engine4::Component
    {
    private:
        int enemyID = 1;

    public:
        explicit EnemyComponent(engine4::GameObject& owner) : engine4::Component(owner) {}

        std::string GetTypeName() const override { return "EnemyComponent"; }

        // assign ID to enemy
        void SetEnemyID(float enemyIDVal) { enemyID = enemyIDVal; }

        float GetEnemyID() { return enemyID; }
    };

}