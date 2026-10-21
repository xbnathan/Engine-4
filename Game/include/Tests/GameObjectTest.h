#pragma once

#include <Neo/GameObject.h>
#include <Neo/Transform.h>
#include <../Components/TestComponent.h>
#include <../Components/TransformTest.h>
#include <Log.h>

namespace neogame {
    inline bool Check(bool condition, const char* message)
    {
        if (condition)
        {
            LOG_ENGINE_INFO("[PASS] {}", message);
        }
        else
        {
            LOG_WARN("[FAIL] {}", message);
        }

        return condition;
    }

    class RemoveRequest : public neo::Component
    {
    public:
        void Update(float deltaTime) override
        {
            gameObject->RemoveComponent<neogame::TestComponent>();
        }
    };

    inline bool TestRemoveComponent()
    {
        LOG_ENGINE_INFO("Testing component removal.");

        neo::GameObject object;
        object.AddComponent<neogame::TestComponent>();

        bool foundBefore = object.GetComponent<neogame::TestComponent>() != nullptr;
        bool removed = object.RemoveComponent<neogame::TestComponent>();
        bool foundAfter = object.GetComponent<neogame::TestComponent>() != nullptr;

        bool passed = true;

        passed &= Check(foundBefore, "Component exists before removal");
        passed &= Check(removed, "RemoveComponent successful removal");
        passed &= Check(!foundAfter, "Component no longer exists after removal");

        return passed;
    }

    inline bool TestRemoveDuringUpdate()
    {
        LOG_ENGINE_INFO("Testing removal during update.");

        neo::GameObject object;

        object.AddComponent<neogame::RemoveRequest>();
        object.AddComponent<neogame::TestComponent>();

        object.Start();
        object.Update(1.0f);

        bool removed =
            object.GetComponent<neogame::TestComponent>() == nullptr;

        return Check(
            removed,
            "Component is safely removed during update");
    }

    inline bool TestGameObject()
    {
        LOG_ENGINE_INFO("Starting GameObject tests.");

        neo::GameObject object;

        auto* transform = object.AddComponent<neo::Transform>();
        auto* test = object.AddComponent<neogame::TestComponent>();
        object.AddComponent<neogame::TransformTest>();

        bool passed = true;
        passed &= TestRemoveComponent();
        passed &= TestRemoveDuringUpdate();

        passed &= Check(object.GetComponent<neo::Transform>() == transform, "GetComponent gets Transform");

        passed &= Check(object.GetComponent<neogame::TestComponent>() == test, "GetComponent gets TestComponent");

        object.Start();
        object.Update(1.0f);

        passed &= Check(test->updateCount == 1, "GameObject updates components");

        passed &= Check(transform->GetPosition().x == 1.0f, "TransformTest changes Transform position");

        LOG_ENGINE_INFO(
            "GameObject tests completed: {}", passed ? 
            "ALL PASSED" : "FAILURES DETECTED");

        return passed;
    }


}
