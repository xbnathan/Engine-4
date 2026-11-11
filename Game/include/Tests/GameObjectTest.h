#pragma once

#include <engine4/GameObject.h>
#include <engine4/Transform.h>
#include <../Components/TestComponent.h>
#include <../Components/TransformTest.h>
//#include <Log.h>

namespace engine4game {
    inline bool Check(bool condition, const char* message)
    {
        if (condition)
        {
            //LOG_ENGINE_INFO("[PASS] {}", message);
        }
        else
        {
            //LOG_WARN("[FAIL] {}", message);
        }

        return condition;
    }

    class RemoveRequest : public engine4::Component
    {
    public:
        void Update(float deltaTime) override
        {
            gameObject->RemoveComponent<engine4game::TestComponent>();
        }
    };

    inline bool TestRemoveComponent()
    {
        //LOG_ENGINE_INFO("Testing component removal.");

        engine4::GameObject object;
        object.AddComponent<engine4game::TestComponent>();

        bool foundBefore = object.GetComponent<engine4game::TestComponent>() != nullptr;
        bool removed = object.RemoveComponent<engine4game::TestComponent>();
        bool foundAfter = object.GetComponent<engine4game::TestComponent>() != nullptr;

        bool passed = true;

        passed &= Check(foundBefore, "Component exists before removal");
        passed &= Check(removed, "RemoveComponent successful removal");
        passed &= Check(!foundAfter, "Component no longer exists after removal");

        return passed;
    }

    inline bool TestRemoveDuringUpdate()
    {
       // LOG_ENGINE_INFO("Testing removal during update.");

        engine4::GameObject object;

        object.AddComponent<engine4game::RemoveRequest>();
        object.AddComponent<engine4game::TestComponent>();

        object.Start();
        object.Update(1.0f);

        bool removed =
            object.GetComponent<engine4game::TestComponent>() == nullptr;

        return Check(
            removed,
            "Component is safely removed during update");
    }

    inline bool TestGameObject()
    {
       // LOG_ENGINE_INFO("Starting GameObject tests.");

        engine4::GameObject object;

        auto* transform = object.AddComponent<engine4::Transform>();
        auto* test = object.AddComponent<engine4game::TestComponent>();
        object.AddComponent<engine4game::TransformTest>();

        bool passed = true;
        passed &= TestRemoveComponent();
        passed &= TestRemoveDuringUpdate();

        passed &= Check(object.GetComponent<engine4::Transform>() == transform, "GetComponent gets Transform");

        passed &= Check(object.GetComponent<engine4game::TestComponent>() == test, "GetComponent gets TestComponent");

        object.Start();
        object.Update(1.0f);

        passed &= Check(test->updateCount == 1, "GameObject updates components");

        passed &= Check(transform->GetPosition().x == 1.0f, "TransformTest changes Transform position");

        //LOG_ENGINE_INFO(
          //  "GameObject tests completed: {}", passed ? 
          //  "ALL PASSED" : "FAILURES DETECTED");

        return passed;
    }


}
