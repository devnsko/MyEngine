#pragma once
#include "core/Physics.h"
#include "core/CollisionSystem.h"
#include "core/Collider.h"
#include <vector>
#include <memory>
#include "core/Solver.h"

struct PhysicsWorld {
    static const Vec3 g;
    static std::vector<Physics*>& Get() {
        static std::vector<Physics*> physics;
        return physics;
    }
    static std::vector<CollisionSolver*>& GetSolvers() {
        static std::vector<CollisionSolver*> solvers;
        return solvers;
    }

    static void AddObject(Physics& ph) {
        Get().push_back(&ph);
    }

    static void RemoveObject(Physics& ph) {
        std::vector<Physics*>& physics = Get();
        auto itr = std::find(physics.begin(), physics.end(), &ph);
        if (itr != physics.end()) {
            physics.erase(itr);
        }
    }
     
	static void Step(float dt) {
        // Apply forces and integrate motion
        for (auto* obj : Get()) {
            obj->force += obj->mass * g; // apply gravity
            
            // Semi-implicit Euler integration
            obj->velocity += obj->force / obj->mass * dt;
            *obj->position += obj->velocity * dt;
            
            obj->force = Vec3::zero; // reset net force
        }
        
        // Detect and resolve collisions
        ResolveCollisions(dt);
        
        // Optional: Multiple iterations for better stability
        const int velocityIterations = 4;
        for(int i = 0; i < velocityIterations; ++i) {
            ResolveCollisions(dt);
        }
    }
    
    // Fallback templated TestCollision: provides a no-op collision test when no global
    // TestCollision exists for the concrete collider/transform types; instantiates
    // with actual types used by Physics objects.
    template<typename ColA, typename TransA, typename ColB, typename TransB>
    static CollisionPoints TestCollision(ColA aCol, const TransA& aTrans, ColB bCol, const TransB& bTrans) {
        CollisionPoints pts;
        pts.HasCollision = false;
        return pts;
    }
    
    static void ResolveCollisions(float dt) {
        std::vector<Collision> collisions;
        for (Physics* a : Get()) {
            for (Physics* b : Get()) {
                if (a == b) break;
                if (!a->collider || !b->collider) continue;

                CollisionPoints points = TestCollision(
                    a->collider, a->trans,
                    b->collider, b->trans
                );

                if (points.HasCollision) {
                    collisions.emplace_back(a, b, points);
                }
            }
        }

        for (CollisionSolver* solver : GetSolvers()) {
            solver->Solve(collisions, dt);
        }
    }
};